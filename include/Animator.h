#ifndef ANIMATOR_H
#define ANIMATOR_H

#include <unordered_map>
#include "Animation.h"

class Animator
{
    public:
        Animator();
        virtual ~Animator();
        std::unordered_map<char*, Animation> animations;
        void play(const char* str);
    protected:

    private:
};

#endif // ANIMATOR_H
