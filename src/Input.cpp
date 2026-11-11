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

    SDL_Event event;

    while(SDL_PollEvent(&event)){
        if(event.type == SDL_QUIT){
            quit = true;
        }else if(event.type == SDL_TEXTINPUT){
            inputText += event.text.text;
        }
    }

    keyboardState = SDL_GetKeyboardState(nullptr);
}

void Input::consumeSinglePresses(){
    if(keyboardState){
        for(int i = 0; i < SDL_NUM_SCANCODES; i++){
            previousKey[i] = keyboardState[i];
        }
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
        case Key::O:
            return SDL_SCANCODE_O;
        case Key::P:
            return SDL_SCANCODE_P;
        case Key::Up:
            return SDL_SCANCODE_UP;
        case Key::Down:
            return SDL_SCANCODE_DOWN;
        case Key::Space:
            return SDL_SCANCODE_SPACE;
        case Key::LCTRL:
            return SDL_SCANCODE_LCTRL;
        case Key::Escape:
            return SDL_SCANCODE_ESCAPE;
        case Key::Backspace:
            return SDL_SCANCODE_BACKSPACE;
        case Key::Return:
            return SDL_SCANCODE_RETURN;
        case Key::Left:
            return SDL_SCANCODE_LEFT;
        case Key::Right:
            return SDL_SCANCODE_RIGHT;
        default:
            return SDL_SCANCODE_UNKNOWN;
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

void Input::startTextInput(){
    SDL_StartTextInput();
}

void Input::stopTextInput(){
    SDL_StopTextInput();
}

std::string Input::getTypedText() const{
    return inputText;
}

void Input::clearTypedText(){
    inputText.clear();
}

void Input::updateTimers(float deltaTime){
    for(int i = 0; i < SDL_NUM_SCANCODES; i++){
        if(keyboardState[i]){
            keyHoldTimes[i] += deltaTime;
        }else{
            keyHoldTimes[i] = 0.0f;
            lastRepeatTimes[i] = 0.0f;
        }
    }
}

bool Input::wasKeyDAS(Key key, float delay, float repeatRate){
    if(wasKeyPressed(key)) return true;

    SDL_Scancode code = getScancode(key);
    float currentHoldTime = keyHoldTimes[code];

    if(keyHoldTimes[code] >= delay){
        float timeSinceDelay = keyHoldTimes[code] - delay;
        if(timeSinceDelay >= lastRepeatTimes[code] + repeatRate){
            lastRepeatTimes[code] = timeSinceDelay;
            return true;
        }
    }
    return false;
}
