#include "Timer.h"

Timer::Timer()
{
    lastCounter = SDL_GetPerformanceCounter();
}

Timer::~Timer(){};

float Timer::deltaTime(){
    Uint64 currCount = SDL_GetPerformanceCounter();
    float dt = static_cast<float>(currCount - lastCounter) / static_cast<float>(SDL_GetPerformanceFrequency());

    lastCounter = currCount;

    if(dt > 0.1f){
        dt = 0.1f;
    }

    return dt;
}
