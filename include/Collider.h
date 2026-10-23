#ifndef COLLIDER_H
#define COLLIDER_H

#include "Geometry.h"

class Collider
{
    public:
        Collider();
        virtual ~Collider();

        Rect bounds;
    protected:

    private:
};

#endif // COLLIDER_H
