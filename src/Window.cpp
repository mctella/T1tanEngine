#include "Window.h"

Window::Window():
    Window(640, 420, "default")
{}

Window::Window(int width, int height, const char* title)
{
    window = SDL_CreateWindow(title, 0, 0, width, height, 0);
}

Window::~Window()
{
    if(window)
        SDL_DestroyWindow(window);
}

SDL_Window* Window::getWindow(){
    return window;
}
