#ifndef GAMECONTEXT_H_INCLUDED
#define GAMECONTEXT_H_INCLUDED

#pragma once

class Input;
class AudioSystem;
class ResourceManager;

struct GameContext{
    Input& input;
    AudioSystem& audio;
    ResourceManager& resources;
};

#endif // GAMECONTEXT_H_INCLUDED
