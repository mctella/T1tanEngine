#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>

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
    Escape,
    LeftArr,
    RightArr
};

class Input
{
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
    private:
        bool quit = false;
        const Uint8* keyboardState = nullptr;
        bool previousKey[SDL_NUM_SCANCODES]{};
        SDL_Scancode getScancode(Key key) const;
};

#endif // INPUT_H
