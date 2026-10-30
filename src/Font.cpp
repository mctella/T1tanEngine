#include "Font.h"

Font::Font(const std::string& path, int fontSize){
    font = TTF_OpenFont(path.c_str(), fontSize);
    if(!font){
        SDL_Log("Failed to load font at %s: %s", path.c_str(), TTF_GetError());
    }
}

Font::~Font(){
    if(font) TTF_CloseFont(font);
}

Texture Font::createTextTexture(Renderer& renderer, const std::string& text, Color color){
    if(!font){
        return Texture();
    }

    SDL_Color sdlColor = { color.r, color.g, color.b, color.a };

    SDL_Surface* surf = TTF_RenderText_Blended(font, text.c_str(), sdlColor);
    if(!surf) return Texture();

    Texture tex = renderer.makeTextureFromSurface(surf);
    SDL_FreeSurface(surf);

    return tex;
}

Font::Font(Font&& other) noexcept {
    font = other.font;
    other.font = nullptr;
}

Font& Font::operator=(Font&& other) noexcept {
    if(this != &other){
        if(font) TTF_CloseFont(font);
        font = other.font;
        other.font = nullptr;
    }
    return *this;
}

