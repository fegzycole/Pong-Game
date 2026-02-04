#ifndef PADDLE_H
#define PADDLE_H

#include "GameObject.h"

class Paddle : public GameObject {
private:
    float speed;
    float initialX, initialY;
    int screenHeight;

public:
    Paddle(float x, float y, float width, float height, float speed, int screenHeight);

    void update(float deltaTime) override;
    void render(Renderer& renderer) const override;

    void moveUp(float deltaTime);
    void moveDown(float deltaTime);
    void reset();
};

#endif // PADDLE_H
