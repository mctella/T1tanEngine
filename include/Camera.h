#ifndef CAMERA_H
#define CAMERA_H

#include "Geometry.h"

class Camera
{
    public:
        Camera();
        virtual ~Camera();

    protected:

    private:
        Vector2 position;
        float width;
        float height;
};

#endif // CAMERA_H
