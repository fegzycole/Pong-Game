#ifndef AI_H

#define AI_H

#include <random>

class Ball;
class Paddle;

class AI {
private:
    float reactionTime;
    float maxSpeed;
    float lastReactionTime;
    float targetY;
    int screenHeight;
    int screenWidth;

    std::mt19937 randomGenerator;
    std::uniform_real_distribution<float> errorDist;

public:
    AI(float reactionTime, float predictionError, float maxSpeed,
       int screenWidth, int screenHeight);

    void update(float deltaTime, const Ball& ball, Paddle& aiPaddle);
    void reset();

private:
    float predictBallY(const Ball& ball, float paddleX);
    void calculateTargetPosition(const Ball& ball, float paddleX);
};

#endif
