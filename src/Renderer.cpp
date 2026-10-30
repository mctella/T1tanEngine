#include "Renderer.h"

Renderer::Renderer(){
}

Renderer::Renderer(Window *window):
    renderer (SDL_CreateRenderer(window->getWindow(), -1, SDL_RENDERER_ACCELERATED)){
    if(!renderer){
        throw InitError();
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
}

Renderer::~Renderer()
{
    if(renderer)
        SDL_DestroyRenderer(renderer);
}

SDL_Renderer* Renderer::getRenderer(){
    return renderer;
}

void Renderer::beginFrame(){
    clear();
}

void Renderer::endFrame(){
    SDL_RenderPresent(renderer);
}

void Renderer::clear(){
    SDL_RenderClear(renderer);
}

void Renderer::setColor(const Color& c){
    setColor(c.r, c.g, c.b, c.a);
}

void Renderer::setColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a){
    SDL_SetRenderDrawColor( renderer, r, g, b, a );
}

void Renderer::drawRect(const Rect& rect, bool fill){
    SDL_FRect r = {
        rect.x,
        rect.y,
        rect.width,
        rect.height
    };
    if(fill){
        SDL_RenderFillRectF(renderer, &r);
    }else{
        SDL_RenderDrawRectF(renderer, &r);
    }
}

void Renderer::drawLine(int startX, int startY, int endX, int endY, bool dotted){
    if(!dotted){
        SDL_RenderDrawLine(renderer, startX, startY, endX, endY);
        return;
    }

    float dx = static_cast<float>(endX - startX);
    float dy = static_cast<float>(endY - startY);
    float len = std::hypot(dx, dy);

    if(len < 1.0f)return;

    const float dashLength = 8.0f;
    const float gapLength = 8.0f;
    const float step = dashLength + gapLength;

    float dirX = dx / len;
    float dirY = dy / len;

    for(float dist = 0.0f; dist < len; dist += step){
        float segEnd = std::min(dist + dashLength, len);

        int x1 = static_cast<int>(startX + dirX*dist);
        int y1 = static_cast<int>(startY + dirY*dist);
        int x2 = static_cast<int>(startX + dirX*segEnd);
        int y2 = static_cast<int>(startY + dirY*segEnd);

        drawLine(x1, y1, x2, y2, false);
    }
}

void Renderer::drawGrid(const Rect& rect, uint8_t rows, uint8_t cols){
    if(!rows || !cols) return;

    float rowSpan = rect.height / rows;
    for(int i = 0; i <= rows; i++){
        drawLine(rect.x,
                 rect.y + (i*rowSpan),
                 rect.x + rect.width,
                 rect.y + (i*rowSpan),
                 false);
    }
    float colSpan = rect.width / cols;
    for(int j = 0; j <= cols; j++){
        drawLine(rect.x + (j*colSpan),
                 rect.y,
                 rect.x + (j*colSpan),
                 rect.y + rect.height,
                 false);
    }
}

void Renderer::drawNumber(const Rect& rect, int num){
    float w = rect.width / 4;
    float h = rect.height / 8;
    Rect pixel = {rect.x, rect.y, w, h};
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 4; j++){
            int bitIdx = 15 - ((i*4)+j);
            if((NUMBERS[num] >> bitIdx) & 1){
                drawRect(pixel, true);
            }
            pixel.x += w;
        }
        pixel.x = rect.x;
        pixel.y += h;
    }
}

void Renderer::drawScore(const Rect& rect, int score, uint8_t length){
    if(!length) return;

    float boxLen = static_cast<float>(rect.width / length);

    Rect box = {
        rect.x,
        rect.y,
        boxLen,
        rect.height
    };

    int start = 1;
    for(uint8_t i = 1; i < length; ++i){
        start *= 10;
    }

    for(uint8_t i = 0; i < length; i++){
        int dig = (score / start) % 10;
        drawNumber(box, dig);
        box.x += boxLen;
        start /= 10;
    }
}

void Renderer::drawTexture(const Texture& texture, const Rect& destination){
    if(!texture.get()) return;
    SDL_Rect dest = convertRect(destination);
    SDL_RenderCopy(renderer, texture.get(), nullptr, &dest);
}

Texture Renderer::createRenderTarget(int width, int height){
    SDL_Texture* rawTex = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        width, height
    );
    if(rawTex){
        SDL_SetTextureBlendMode(rawTex, SDL_BLENDMODE_BLEND);
    }

    return Texture(rawTex, width, height);
}

void Renderer::setRenderTarget(Texture* target){
    if(target){
        SDL_SetRenderTarget(renderer, target->get());
    }else{
        SDL_SetRenderTarget(renderer, nullptr);
    }
}

Texture Renderer::makeTextureFromMap8(const uint8_t* tile, uint8_t pixSize, const Color palette[], uint16_t w, uint16_t h, uint8_t numPix){
    Texture newTex = createRenderTarget(w, h);
    setRenderTarget(&newTex);

    setColor(palette[0]);
    drawRect({0, 0, static_cast<float>(w), static_cast<float>(h)}, 1);

    uint8_t prevShade = 255;
    Rect pixel = {
        0,
        0,
        static_cast<float>(pixSize),
        static_cast<float>(pixSize)
    };

    uint16_t size = numPix*numPix;

    for(uint8_t i = 0; i < numPix; i++){
        for(uint8_t j = 0; j < numPix; j++){
            if(tile[size + i*numPix + j] != 128){
                if(tile[size + i*numPix +j ] != prevShade){
                    setColor(calculateShade(palette[tile[i*numPix + j]], tile[size + i*numPix + j]));
                    prevShade = tile[size + i*numPix + j];
                }
                drawRect(pixel, true);
            }
            pixel.x += pixSize;
        }
        pixel.x = 0;
        pixel.y += pixSize;
    }

    // Reset rendering back to the main screen
    setRenderTarget(nullptr);
    return newTex;
}

Texture Renderer::makeTextureFromSurface(SDL_Surface* surface){
    if(!surface){
        return Texture();
    }
    SDL_Texture* rawTex = SDL_CreateTextureFromSurface(renderer, surface);

    if(!rawTex){
        return Texture();
    }

    int width = 0;
    int height = 0;

    SDL_QueryTexture(rawTex, nullptr, nullptr, &width, &height);

    return Texture(rawTex, width, height);
}
