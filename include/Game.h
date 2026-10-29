#ifndef GAME_H
#define GAME_H

#include "GameContext.h"
#include "Geometry.h"
#include "Countdown.h"
#include "Input.h"
#include "AudioSystem.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Font.h"
#include <algorithm>
#include <vector>
#include <random>
#include <array>

class Game
{
    public:
        Game();
        virtual ~Game() = default;

        virtual void init(GameContext& context, Renderer& renderer) = 0;
        virtual void update(float deltaTime, GameContext& context) = 0;
        virtual void render(Renderer& renderer) = 0;
};

#endif // GAME_H
