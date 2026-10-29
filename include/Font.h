#ifndef FONT_H
#define FONT_H

#pragma once
#include <SDL2/SDL_ttf.h>
#include <string>
#include "Texture.h"
#include "Renderer.h"


class Font
{
    private:
        TTF_Font* font = nullptr;

    public:
        Font(const std::string& path, int fontSize);
        ~Font();

        Texture createTextTexture(Renderer& renderer, const std::string& text, Color color);
};

#endif // FONT_H
