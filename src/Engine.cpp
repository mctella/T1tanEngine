#include "Engine.h"
#include "InitError.h"

Engine::Engine(Uint32 flags, int width, int height, const char* name):
    sdl(flags), window(width, height, name), renderer(&window), context{input, audio, resources, scenes}
    {
}

Engine::~Engine(){
}

Renderer* Engine::getRenderer(){
    return &renderer;
}

void Engine::setFPS(double fps){
    targetFrameMs = 1000.0 / fps;
}

void Engine::run(){
    Timer timer;

    constexpr double fixedDt = 1.0 / 120.0;
    double accumulator = 0.0;
    const double frequency = static_cast<double>(SDL_GetPerformanceFrequency());

    while(true){
        const Uint64 frameStart = SDL_GetPerformanceCounter();

        //
        context.scenes.processPendingChanges(context, renderer);

        input.pollEvents();
        if(input.quitRequested()){
            break;
        }

        const float dt = timer.deltaTime();
        accumulator += dt;

        while(accumulator >= fixedDt){
            //game.update(static_cast<float>(fixedDt), context);
            context.scenes.update(static_cast<float>(fixedDt), context);
            accumulator -= fixedDt;
            input.consumeSinglePresses();
            input.updateTimers(fixedDt);
        }

        renderer.beginFrame();
        //game.render(renderer);
        context.scenes.render(renderer);
        renderer.endFrame();

        const double elapsedMs = (SDL_GetPerformanceCounter() - frameStart) * 1000.0 / frequency;
        const double remainingMs = targetFrameMs - elapsedMs;

        if(remainingMs > 0.0){
            SDL_Delay(static_cast<Uint32>(std::ceil(remainingMs)));
        }
    }
}


void Engine::toggleCursor(){
    window.toggleCursor();
}

void Engine::setCursor(bool state){
    window.setCursor(state);
}

bool Engine::isCursorOn(){
    return window.isCursorOn();
}

GameContext Engine::getContext(){
    return context;
}
