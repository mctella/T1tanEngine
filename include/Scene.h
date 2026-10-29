#ifndef SCENE_H
#define SCENE_H

#include "Renderer.h"
#include "GameContext.h"

class Scene
{
    public:
        Scene();
        virtual ~Scene();

        virtual void init(GameContext& context, Renderer& renderer) = 0;
        virtual void update(float deltaTime, GameContext& context) = 0;
        virtual void render(Renderer& renderer) = 0;

    protected:

    private:
};

#endif // SCENE_H
