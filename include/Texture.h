#ifndef TEXTURE_H
#define TEXTURE_H

#include "Renderer.h"
#include "SDL2/SDL.h"

class Renderer;

class Texture
{
    public:
        Texture() = default;
        Texture(SDL_Texture* tex, int width, int height);

        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        Texture(Texture&& other) noexcept;

        Texture& operator=(Texture&& other) noexcept;

        SDL_Texture* get() const { return sdlTexture; }
        int getWidth() const { return w; }
        int getHeight() const { return h; }
    private:
        SDL_Texture* sdlTexture = nullptr;
        int w = 0;
        int h = 0;
};

#endif // TEXTURE_H
