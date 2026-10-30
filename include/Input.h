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
    private:
        bool quit = false;
        const Uint8* keyboardState = nullptr;
        bool previousKey[SDL_NUM_SCANCODES]{};
        SDL_Scancode getScancode(Key key) const;
};

#endif // INPUT_H
