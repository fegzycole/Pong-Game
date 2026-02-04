#include "../include/CollisionDetector.h"
#include "../include/Ball.h"
#include "../include/Paddle.h"
#include <cmath>
#include <algorithm>

bool CollisionDetector::checkCircleRect(float circleX, float circleY, float radius,
                                        float rectX, float rectY, float rectW, float rectH) {
    // Find closest point on rectangle to circle
    float closestX = std::max(rectX, std::min(circleX, rectX + rectW));
    float closestY = std::max(rectY, std::min(circleY, rectY + rectH));

    // Distance between circle center and closest point
    float distanceX = circleX - closestX;
    float distanceY = circleY - closestY;
    float distanceSquared = distanceX * distanceX + distanceY * distanceY;

    return distanceSquared < (radius * radius);
}

bool CollisionDetector::checkBallPaddle(const Ball& ball, const Paddle& paddle) {
    return checkCircleRect(ball.getX(), ball.getY(), ball.getRadius(),
                          paddle.getX(), paddle.getY(),
                          paddle.getWidth(), paddle.getHeight());
}

bool CollisionDetector::checkBallTopWall(const Ball& ball) {
    return ball.getY() - ball.getRadius() <= 0;
}

bool CollisionDetector::checkBallBottomWall(const Ball& ball, int screenHeight) {
    return ball.getY() + ball.getRadius() >= screenHeight;
}

bool CollisionDetector::checkBallLeftBounds(const Ball& ball) {
    return ball.getX() - ball.getRadius() < 0;
}

bool CollisionDetector::checkBallRightBounds(const Ball& ball, int screenWidth) {
    return ball.getX() + ball.getRadius() > screenWidth;
}
