#ifndef ANIMATION_H
#define ANIMATION_H


class Animation
{
    public:
        Animation();
        virtual ~Animation();

        void addFrame();
        void update(float deltaTime);
    protected:

    private:
};

#endif // ANIMATION_H
