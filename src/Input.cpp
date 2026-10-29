#include "Input.h"

Input::Input()
{
    keyboardState = SDL_GetKeyboardState(nullptr);
}

Input::~Input()
{
    //dtor
}

void Input::pollEvents(){
    for(int i = 0; i < SDL_NUM_SCANCODES; i++){
        previousKey[i] = keyboardState[i];
    }
    SDL_Event event;

    while(SDL_PollEvent(&event)){
        if(event.type == SDL_QUIT){
            quit = true;
        }
    }

    keyboardState = SDL_GetKeyboardState(nullptr);
}

void Input::consumeSinglePresses(){
    for(int i = 0; i < SDL_NUM_SCANCODES; i++){
        previousKey[i] = keyboardState[i];
    }
}

bool Input::isKeyDown(Key key) const{
    SDL_Scancode code = getScancode(key);
    return keyboardState[code];
}

bool Input::wasKeyPressed(Key key) const{
    SDL_Scancode code = getScancode(key);

    return keyboardState[code] && !previousKey[code];
}

SDL_Scancode Input::getScancode(Key key) const{
    switch(key){
        case Key::Q:
            return SDL_SCANCODE_Q;
        case Key::W:
            return SDL_SCANCODE_W;
        case Key::E:
            return SDL_SCANCODE_E;
        case Key::A:
            return SDL_SCANCODE_A;
        case Key::S:
            return SDL_SCANCODE_S;
        case Key::D:
            return SDL_SCANCODE_D;
        case Key::G:
            return SDL_SCANCODE_G;
        case Key::P:
            return SDL_SCANCODE_P;
        case Key::Up:
            return SDL_SCANCODE_UP;
        case Key::Down:
            return SDL_SCANCODE_DOWN;
        case Key::Space:
            return SDL_SCANCODE_SPACE;
        case Key::Escape:
            return SDL_SCANCODE_ESCAPE;
        case Key::LeftArr:
            return SDL_SCANCODE_LEFT;
        case Key::RightArr:
            return SDL_SCANCODE_RIGHT;
    }
}

bool Input::quitRequested() const{
    return quit;
}

void Input::setQuit(bool q){
    quit = q;
}

void Input::clearInput(){
    for(int i = 0; i < SDL_NUM_SCANCODES; i++){
        previousKey[i] = keyboardState[i];
    }
}
