#ifndef SCENE_H
#define SCENE_H

#include "Renderer.h"

class Scene
{
    public:
        Scene();
        virtual ~Scene();

        virtual void update(float dt) = 0;
        virtual void render(Renderer& renderer) = 0;

    protected:

    private:
};

#endif // SCENE_H
