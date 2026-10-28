#ifndef SPRITE_H
#define SPRITE_H

#include "Texture.h"
#include "Geometry.h"

class Sprite
{
    public:
        Sprite();
        virtual ~Sprite();

        Texture* texture;
        Rect sourceRect;
    protected:

    private:
};

#endif // SPRITE_H
