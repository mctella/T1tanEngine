#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include <string>

enum class Key{
    Q,
    W,
    E,
    A,
    S,
    D,
    G,
    O,
    P,
    Up,
    Down,
    Space,
    LCTRL,
    Escape,
    Backspace,
    Return,
    Left,
    Right
};

class Input
{
    private:
        std::string inputText;
        float keyHoldTimes[SDL_NUM_SCANCODES] = {0.0f};
        float lastRepeatTimes[SDL_NUM_SCANCODES] = {0.0f};
    public:
        Input();
        virtual ~Input();
        void pollEvents();

        bool isKeyDown(Key key) const;
        bool wasKeyPressed(Key key) const;

        bool quitRequested() const;
        void setQuit(bool q);

        void consumeSinglePresses();
        void clearInput();

        void startTextInput();
        void stopTextInput();
        std::string getTypedText() const;
        void clearTypedText();

        void updateTimers(float deltaTime);

        bool wasKeyDAS(Key key, float delay = 0.4f, float repeatRate = 0.05f);
    private:
        bool quit = false;
        const Uint8* keyboardState = nullptr;
        bool previousKey[SDL_NUM_SCANCODES]{};
        SDL_Scancode getScancode(Key key) const;
};

#endif // INPUT_H
