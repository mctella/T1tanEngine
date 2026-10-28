#ifndef WINDOW_H
#define WINDOW_H

#include "SDL2/SDL.h"

class Window
{
    public:
        Window();
        Window(int width, int height, const char* title, bool cursor = true);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        SDL_Window* getWindow();

        void toggleCursor();
        void setCursor(bool state);
        bool isCursorOn();
    private:
        SDL_Window* window = nullptr;
        bool cursor = true;
};

#endif // WINDOW_H
