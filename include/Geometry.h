#ifndef GEOMETRY_H
#define GEOMETRY_H

#include "SDL2/SDL.h"
#include <cmath>

struct Vector2{
    float x;
    float y;

    float speed;

    Vector2 operator+(const Vector2&) const;
    Vector2 operator-(const Vector2&) const;
    Vector2 operator*(float scalar) const;
};

void setAngle(float angle, Vector2 &v);

struct Rect{
    float x;
    float y;
    float width;
    float height;
};

struct Transform{
    Vector2 position;
    Vector2 scale{1.f, 1.f};
    float rotation{0.f};
};

struct Color{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

namespace ColorCodes{
    inline constexpr Color BLACK = {0, 0, 0, 255};
    inline constexpr Color WHITE = {255, 255, 255, 255};
    inline constexpr Color RED = {255, 0, 0, 255};
    inline constexpr Color GREEN = {0, 255, 0, 255};
    inline constexpr Color BLUE = {0, 0, 255, 255};
    inline constexpr Color YELLOW = {255, 255, 0, 255};
    inline constexpr Color PURPLE = {255, 0, 255, 255};
    inline constexpr Color CYAN = {0, 255, 255, 255};
    inline constexpr Color ORANGE = {255, 165, 0, 255};
    inline constexpr Color VIOLET = {127, 0, 255, 255};
    inline constexpr Color PEARL_RIVER = {217, 221, 220};
    inline constexpr Color BRONZE = {206, 137, 70};
    inline constexpr Color SILVER = {192, 192, 192};
    inline constexpr Color GOLD = {212, 175, 55};
}

/*
constexpr bool NUMBERS[10][6][4] = {
    {
        {true, true, true, true},
        {true, false, false, true},
        {true, false, false, true},
        {true, false, false, true},
        {true, false, false, true},
        {true, true, true, true}
    },
    {
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true}
    },
    {
        {true, true, true, true},
        {false, false, false, true},
        {true, true, true, true},
        {true, false, false, false},
        {true, false, false, false},
        {true, true, true, true}
    },
    {
        {true, true, true, true},
        {false, false, false, true},
        {true, true, true, true},
        {false, false, false, true},
        {false, false, false, true},
        {true, true, true, true}
    },
    {
        {true, false, false, true},
        {true, false, false, true},
        {true, true, true, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true},
    },
    {
        {true, true, true, true},
        {true, false, false, false},
        {true, true, true, true},
        {false, false, false, true},
        {false, false, false, true},
        {true, true, true, true}
    },
    {
        {true, false, false, false},
        {true, false, false, false},
        {true, true, true, true},
        {true, false, false, true},
        {true, false, false, true},
        {true, true, true, true}
    },
    {
        {true, true, true, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true},
        {false, false, false, true}
    },
    {
        {true, true, true, true},
        {true, false, false, true},
        {true, true, true, true},
        {true, false, false, true},
        {true, false, false, true},
        {true, true, true, true}
    },
    {
        {true, true, true, true},
        {true, false, false, true},
        {true, true, true, true},
        {false, false, false, true},
        {false, false, false, true},
        {true, true, true, true}
    }
};*/

inline constexpr uint32_t NUMBERS[10] = {
    0xAE00EAAA,
    0x4E004C44,
    0x8E00E2E8,
    0x2E00E2E2,
    0x2200AAE2,
    0x2E00E8E2,
    0xAE00E8EA,
    0x4400E224,
    0xAE00EAEA,
    0x2E00EAE2
};

SDL_Rect convertRect(const Rect& r);

bool intersects(const Rect& a, const Rect& b);
bool hitUpBound(const Rect& a);
bool hitLoBound(const Rect& a, int height);
bool hitRBound(const Rect& a, int width, int padding);
bool hitLBound(const Rect& a, int padding);

Color calculateHighlight(Color base);
Color calculateShadow(Color base);
Color calculateShade(Color base, uint8_t shade);

#endif // GEOMETRY_H
