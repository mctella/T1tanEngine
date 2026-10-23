#include "Geometry.h"

void setAngle(float angle, Vector2& v){
    float newAngle = angle * M_PI / 180.f;
    v.x = cos(newAngle) * v.speed;
    v.y = sin(newAngle) * v.speed;
}

SDL_Rect convertRect(const Rect& r){
    SDL_Rect res;

    res.x = static_cast<int>(r.x);
    res.y = static_cast<int>(r.y);
    res.w = static_cast<int>(r.width);
    res.h = static_cast<int>(r.height);

    return res;
}

bool intersects(const Rect& a, const Rect& b){
    return a.x < b.x + b.width &&
        a.x + a.width > b.x &&
        a.y < b.y + b.height &&
        a.y + a.height > b.y;
}

bool hitUpBound(const Rect& a){
    return a.y < 0;
}

bool hitLoBound(const Rect& a, int height){
    return a.y + a.height > height;
}

bool hitRBound(const Rect& a, int width, int padding){
    return a.x + a.width > width - padding;
}

bool hitLBound(const Rect& a, int padding){
    return a.x < padding;
}

Color calculateHighlight(Color base){
    float mix = 0.5f;
    return{
        static_cast<uint8_t>(base.r + (255 - base.r) * mix),
        static_cast<uint8_t>(base.g + (255 - base.g) * mix),
        static_cast<uint8_t>(base.b + (255 - base.b) * mix),
        base.a
    };
}

Color calculateShadow(Color base){
    float mix = 0.5f;
    return{
        static_cast<uint8_t>(base.r * mix),
        static_cast<uint8_t>(base.g * mix),
        static_cast<uint8_t>(base.b * mix),
        base.a
    };
}

Color calculateShade(Color base, uint8_t shade){
    if(shade <= 128){
        return{
            static_cast<uint8_t>(std::min(255, (base.r * shade) >> 7)),
            static_cast<uint8_t>(std::min(255, (base.g * shade) >> 7)),
            static_cast<uint8_t>(std::min(255, (base.b * shade) >> 7)),
            base.a
        };
    }else{
        uint8_t intensity = shade - 128;

        return{
            static_cast<uint8_t>(base.r + (((255 - base.r) * intensity) >> 7)),
            static_cast<uint8_t>(base.g + (((255 - base.g) * intensity) >> 7)),
            static_cast<uint8_t>(base.b + (((255 - base.b) * intensity) >> 7)),
            base.a
        };
    }

}
