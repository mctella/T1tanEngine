#ifndef RENDERER_H
#define RENDERER_H

#include "Window.h"
#include "Texture.h"
#include "Geometry.h"
#include "SDL2/SDL.h"
#include "InitError.h"

class Texture;

class Renderer
{
    public:
        Renderer();
        Renderer(Window* window);
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        void beginFrame();
        void endFrame();

        SDL_Renderer* getRenderer();

        void clear();
        void present();

        void setColor(const Color &c);
        void setColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a);

        void drawLine(int startX, int startY, int endX, int endY, bool dotted);
        void drawGrid(const Rect& rect, uint8_t rows, uint8_t cols);
        void drawTexture(const Texture& texture, const Rect& destination);
        void drawRect(const Rect& rect, bool fill);
        void drawText(const char* str);
        void drawNumber(const Rect& rect, int num);
        void drawScore(const Rect& rect, int score, uint8_t length);

        Texture createRenderTarget(int width, int height);
        void setRenderTarget(Texture* target);

        Texture makeTextureFromSurface(SDL_Surface* surface);
        Texture makeTextureFromMap8(const uint8_t* tile, uint8_t pixSize, const Color palette[], uint16_t w, uint16_t h, uint8_t numPix);
    private:
        SDL_Renderer *renderer = nullptr;
};

#endif // RENDERER_H
