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
        Font() = default;
        Font(const std::string& path, int fontSize);
        ~Font();

        TTF_Font* getFont() { return font; }

        Font(const Font&) = delete;
        Font& operator=(const Font&) = delete;

        Font(Font&& other) noexcept;
        Font& operator=(Font&& other) noexcept;

        Texture createTextTexture(Renderer& renderer, const std::string& text, Color color);
};

#endif // FONT_H
