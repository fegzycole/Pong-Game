#include "../include/AI.h"
#include "../include/Ball.h"
#include "../include/Paddle.h"
#include <cmath>
#include <algorithm>

AI::AI(float reactionTime, float predictionError, float maxSpeed,
       int screenWidth, int screenHeight)
    : reactionTime(reactionTime),
      maxSpeed(maxSpeed),
      lastReactionTime(0.0f),
      targetY(screenHeight / 2.0f),
      screenHeight(screenHeight),
      screenWidth(screenWidth),
      randomGenerator(std::random_device()()),
      errorDist(-predictionError, predictionError) {
}

void AI::update(float deltaTime, const Ball& ball, Paddle& aiPaddle) {
    // Accumulate time since last reaction
    lastReactionTime += deltaTime * 1000.0f;  // Convert to milliseconds

    // Only react every reactionTime milliseconds
    if (lastReactionTime >= reactionTime) {
        lastReactionTime = 0.0f;

        // Recalculate target with prediction error
        calculateTargetPosition(ball, aiPaddle.getX());
    }

    // Move toward target position (with speed limit)
    float paddleCenter = aiPaddle.getY() + aiPaddle.getHeight() / 2.0f;
    float difference = targetY - paddleCenter;

    // Dead zone to prevent jitter
    if (std::abs(difference) > 5.0f) {
        if (difference > 0) {
            aiPaddle.moveDown(deltaTime * maxSpeed);
        } else {
            aiPaddle.moveUp(deltaTime * maxSpeed);
        }
    }
}

void AI::reset() {
    lastReactionTime = 0.0f;
    targetY = screenHeight / 2.0f;
}

void AI::calculateTargetPosition(const Ball& ball, float paddleX) {
    // Only predict if ball is moving toward AI paddle
    bool ballMovingTowardPaddle = false;

    if (paddleX > screenWidth / 2) {
        // AI is on right side
        ballMovingTowardPaddle = ball.getVelocityX() > 0;
    } else {
        // AI is on left side
        ballMovingTowardPaddle = ball.getVelocityX() < 0;
    }

    if (ballMovingTowardPaddle && ball.getIsServed()) {
        targetY = predictBallY(ball, paddleX);

        // Add random error
        float error = errorDist(randomGenerator);
        targetY += error;

        // Clamp to screen bounds
        targetY = std::max(0.0f, std::min(targetY, static_cast<float>(screenHeight)));
    }
}

float AI::predictBallY(const Ball& ball, float paddleX) {
    // Calculate time for ball to reach paddle
    float distanceX = std::abs(paddleX - ball.getX());
    float velocityXAbs = std::abs(ball.getVelocityX());

    if (velocityXAbs < 0.01f) {
        return ball.getY();  // Ball not moving horizontally
    }

    float timeToReach = distanceX / velocityXAbs;
    float predictedY = ball.getY() + ball.getVelocityY() * timeToReach;

    // Account for wall bounces (simple reflection)
    while (predictedY < 0 || predictedY > screenHeight) {
        if (predictedY < 0) {
            predictedY = -predictedY;
        }
        if (predictedY > screenHeight) {
            predictedY = 2 * screenHeight - predictedY;
        }
    }

    return predictedY;
}
