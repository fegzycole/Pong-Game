#include "Ball.h"

#include "Renderer.h"

#include "Constants.h"

#include <cmath>

#include <algorithm>

Ball::Ball(float x, float y, float radius)
    : GameObject(x, y, radius * 2, radius * 2),
      radius(radius),
      baseSpeed(Constants::BALL_BASE_SPEED),
      currentSpeed(Constants::BALL_BASE_SPEED),
      speedIncrement(Constants::BALL_SPEED_INCREMENT),
      isServed(false),
      initialX(x),
      initialY(y) {
}

void Ball::update(float deltaTime) {
    if (!isServed) return;

    x += velocityX * deltaTime;
    y += velocityY * deltaTime;
}

void Ball::render(Renderer& renderer) const {
    renderer.drawCircle(x, y, radius,
                        Constants::Colors::FOREGROUND_R,
                        Constants::Colors::FOREGROUND_G,
                        Constants::Colors::FOREGROUND_B);
}

void Ball::serve(bool toLeft, float angle) {
    isServed = true;
    currentSpeed = baseSpeed;

    float radians = angle * M_PI / 180.0f;

    velocityX = (toLeft ? -1.0f : 1.0f) * std::cos(radians) * currentSpeed;
    velocityY = std::sin(radians) * currentSpeed;
}

void Ball::reverseX() {
    velocityX = -velocityX;
}

void Ball::reverseY() {
    velocityY = -velocityY;
}

void Ball::increaseSpeed() {
    currentSpeed += speedIncrement;
    currentSpeed = std::min(currentSpeed, baseSpeed * 2.0f);

    float magnitude = std::sqrt(velocityX * velocityX + velocityY * velocityY);
    if (magnitude > 0) {
        velocityX = (velocityX / magnitude) * currentSpeed;
        velocityY = (velocityY / magnitude) * currentSpeed;
    }
}

void Ball::addSpin(float spinFactor) {

    velocityY += spinFactor;

    float magnitude = std::sqrt(velocityX * velocityX + velocityY * velocityY);
    if (magnitude > 0) {
        velocityX = (velocityX / magnitude) * currentSpeed;
        velocityY = (velocityY / magnitude) * currentSpeed;
    }
}

void Ball::reset() {
    x = initialX;
    y = initialY;
    velocityX = 0.0f;
    velocityY = 0.0f;
    isServed = false;
    currentSpeed = baseSpeed;
}
