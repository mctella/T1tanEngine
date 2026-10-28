#include "Texture.h"

Texture::Texture(SDL_Texture* tex, int width, int height) :
    sdlTexture(tex), w(width), h(height) {}

Texture::~Texture(){
    if(sdlTexture){
        SDL_DestroyTexture(sdlTexture);
    }
}

Texture::Texture(Texture&& other) noexcept {
    sdlTexture = other.sdlTexture;
}

Texture& Texture::operator=(Texture&& other) noexcept {
    if(this != &other){
        if(sdlTexture) SDL_DestroyTexture(sdlTexture);
        sdlTexture = other.sdlTexture;
        w = other.w;
        h = other.h;
        other.sdlTexture = nullptr;
    }
    return *this;
}
