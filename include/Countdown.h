#ifndef COUNTDOWN_H
#define COUNTDOWN_H


class Countdown
{
    public:
        void start(float seconds){
            remaining = seconds;
            active = true;
        }

        void update(float dt){
            if(!active){
                return;
            }
            remaining -= dt;
            if(remaining <= 0.0f){
                remaining = 0.0f;
                active = false;
            }
        }

        bool finished() const{
            return !active;
        }

        bool isActive() const{
            return active;
        }

        float getRemaining() const{
            return remaining;
        }
    private:
        float remaining = 0.0f;
        bool active = false;
};

#endif // COUNTDOWN_H
