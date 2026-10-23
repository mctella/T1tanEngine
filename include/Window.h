#ifndef WINDOW_H
#define WINDOW_H

#include "SDL2/SDL.h"

class Window
{
    public:
        Window();
        Window(int width, int height, const char* title);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        SDL_Window* getWindow();

    private:
        SDL_Window* window = nullptr;
};

#endif // WINDOW_H
