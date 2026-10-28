#include "Window.h"

Window::Window():
    Window(640, 420, "default", true)
{}

Window::Window(int width, int height, const char* title, bool cursor)
{
    window = SDL_CreateWindow(title, 0, 0, width, height, 0);
    setCursor(cursor);
}

Window::~Window()
{
    if(window)
        SDL_DestroyWindow(window);
}

SDL_Window* Window::getWindow(){
    return window;
}

void Window::toggleCursor(){
    setCursor(!cursor);
}

void Window::setCursor(bool state){
    SDL_ShowCursor((state) ? SDL_ENABLE : SDL_DISABLE);
    cursor = state;
}

bool Window::isCursorOn(){
    return cursor;
}
