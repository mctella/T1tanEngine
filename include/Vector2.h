#ifndef VECTOR2_H
#define VECTOR2_H


class Vector2
{
    public:
        Vector2();
        virtual ~Vector2();

    protected:

    private:
        float x{};
        float y{};

        Vector2 operator+(const Vector2&) const;
        Vector2 operator-(const Vector2&) const;
        Vector2 operator*(float scalar) const;
};

#endif // VECTOR2_H
