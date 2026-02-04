#include "../include/Ball.h"
#include "../include/Renderer.h"
#include "../include/Constants.h"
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

    // Convert angle to radians
    float radians = angle * M_PI / 180.0f;

    // Set velocity based on direction and angle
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
    currentSpeed = std::min(currentSpeed, baseSpeed * 2.0f);  // Cap at 2x base speed

    // Update velocity magnitudes
    float magnitude = std::sqrt(velocityX * velocityX + velocityY * velocityY);
    if (magnitude > 0) {
        velocityX = (velocityX / magnitude) * currentSpeed;
        velocityY = (velocityY / magnitude) * currentSpeed;
    }
}

void Ball::addSpin(float spinFactor) {
    // Modify Y velocity based on where ball hit paddle
    velocityY += spinFactor;

    // Normalize velocity vector while maintaining current speed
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
