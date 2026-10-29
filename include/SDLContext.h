#ifndef SDLCONTEXT_H
#define SDLCONTEXT_H

#include <SDL2/SDL.h>
#include "InitError.h"

class SDLContext
{
    public:
        SDLContext(Uint32 flags){
            if(SDL_Init(flags) != 0){
                throw InitError();
            }
            if(TTF_Init() == -1){
                throw InitError();
            }
        };

        ~SDLContext(){
            SDL_Quit();
            TTF_Quit();
        }

        SDLContext(const SDLContext&) = delete;
        SDLContext& operator=(const SDLContext&) = delete;
};

#endif // SDLCONTEXT_H
