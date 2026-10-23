#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "Renderer.h"
#include "Geometry.h"

class GameObject
{
    public:
        GameObject();
        virtual ~GameObject() = default;

        virtual void update(float deltaTime){}
        virtual void render(Renderer& renderer){}

        Transform transform;

    protected:

    private:
};

#endif // GAMEOBJECT_H
