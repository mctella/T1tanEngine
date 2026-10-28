#ifndef TIMER_H
#define TIMER_H

#include <SDL2/SDL.h>

class Timer
{
    public:
        Timer();
        virtual ~Timer();
        float deltaTime();

    private:
        Uint64 lastCounter;
};

#endif // TIMER_H
