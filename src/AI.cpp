#include "AI.h"

#include "Ball.h"

#include "Paddle.h"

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

    lastReactionTime += deltaTime * 1000.0f;

    if (lastReactionTime >= reactionTime) {
        lastReactionTime = 0.0f;

        calculateTargetPosition(ball, aiPaddle.getX());
    }

    float paddleCenter = aiPaddle.getY() + aiPaddle.getHeight() / 2.0f;
    float difference = targetY - paddleCenter;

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

    bool ballMovingTowardPaddle = false;

    if (paddleX > screenWidth / 2) {

        ballMovingTowardPaddle = ball.getVelocityX() > 0;
    } else {

        ballMovingTowardPaddle = ball.getVelocityX() < 0;
    }

    if (ballMovingTowardPaddle && ball.getIsServed()) {
        targetY = predictBallY(ball, paddleX);

        float error = errorDist(randomGenerator);
        targetY += error;

        targetY = std::max(0.0f, std::min(targetY, static_cast<float>(screenHeight)));
    }
}

float AI::predictBallY(const Ball& ball, float paddleX) {

    float distanceX = std::abs(paddleX - ball.getX());
    float velocityXAbs = std::abs(ball.getVelocityX());

    if (velocityXAbs < 0.01f) {
        return ball.getY();
    }

    float timeToReach = distanceX / velocityXAbs;
    float predictedY = ball.getY() + ball.getVelocityY() * timeToReach;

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
