#include "../include/Paddle.h"
#include "../include/Renderer.h"
#include "../include/Constants.h"
#include <algorithm>

Paddle::Paddle(float x, float y, float width, float height, float speed, int screenHeight)
    : GameObject(x, y, width, height), speed(speed), initialX(x), initialY(y), screenHeight(screenHeight) {
}

void Paddle::update(float /*deltaTime*/) {
    // Paddle movement is handled by moveUp/moveDown methods
}

void Paddle::render(Renderer& renderer) const {
    renderer.drawRect(x, y, width, height,
                      Constants::Colors::FOREGROUND_R,
                      Constants::Colors::FOREGROUND_G,
                      Constants::Colors::FOREGROUND_B);
}

void Paddle::moveUp(float deltaTime) {
    y -= speed * deltaTime;
    y = std::max(y, 0.0f);  // Clamp to top
}

void Paddle::moveDown(float deltaTime) {
    y += speed * deltaTime;
    y = std::min(y, static_cast<float>(screenHeight) - height);  // Clamp to bottom
}

void Paddle::reset() {
    x = initialX;
    y = initialY;
    velocityX = 0.0f;
    velocityY = 0.0f;
}
