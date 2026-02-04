#ifndef BALL_H
#define BALL_H

#include "GameObject.h"

class Ball : public GameObject {
private:
    float radius;
    float baseSpeed;
    float currentSpeed;
    float speedIncrement;
    bool isServed;
    float initialX, initialY;

public:
    Ball(float x, float y, float radius);

    void update(float deltaTime) override;
    void render(Renderer& renderer) const override;

    void serve(bool toLeft, float angle = 0.0f);
    void reverseX();
    void reverseY();
    void increaseSpeed();
    void addSpin(float spinFactor);
    void reset();

    bool getIsServed() const { return isServed; }
    float getRadius() const { return radius; }
};

#endif // BALL_H
