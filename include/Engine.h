#ifndef ENGINE_H
#define ENGINE_H

#include "SDL2/SDL.h"
#include "Game.h"
#include "Window.h"
#include "Renderer.h"
#include "Input.h"
#include "AudioSystem.h"
#include "ResourceManager.h"
#include "Timer.h"
#include "SceneManager.h"
#include "SDLContext.h"

// The main class
class Engine{
    public:
        // Constructor. Flags are needed by SLD_Init to know what to initialize
        //width and height are the Window size, name is the title
        Engine(Uint32 flags, int width, int height, const char* name);
        ~Engine();
        // Main loop function. Only needs the game
        void run();
        // Returns renderer
        Renderer* getRenderer();

        void setFPS(double fps);

        void toggleCursor();
        void setCursor(bool state);
        bool isCursorOn();

        GameContext getContext();
    private:
        double targetFrameMs = 1000.0 / 120.0;

        SDLContext sdl; // needed for communication with SDL lib

        Window window;
        Renderer renderer;

        Input input;
        AudioSystem audio;
        ResourceManager resources;
        SceneManager scenes;

        GameContext context;
};

#endif // ENGINE_H
