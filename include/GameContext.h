#ifndef GAMECONTEXT_H_INCLUDED
#define GAMECONTEXT_H_INCLUDED

#pragma once

class Input;
class AudioSystem;
class ResourceManager;
class SceneManager;

struct GameContext{
    Input& input;
    AudioSystem& audio;
    ResourceManager& resources;
    SceneManager& scenes;
};

#endif // GAMECONTEXT_H_INCLUDED
