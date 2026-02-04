#ifndef COLLISIONDETECTOR_H
#define COLLISIONDETECTOR_H

class Ball;
class Paddle;

class CollisionDetector {
public:
    static bool checkCircleRect(float circleX, float circleY, float radius,
                                float rectX, float rectY, float rectW, float rectH);

    static bool checkBallPaddle(const Ball& ball, const Paddle& paddle);
    static bool checkBallTopWall(const Ball& ball);
    static bool checkBallBottomWall(const Ball& ball, int screenHeight);
    static bool checkBallLeftBounds(const Ball& ball);
    static bool checkBallRightBounds(const Ball& ball, int screenWidth);
};

#endif // COLLISIONDETECTOR_H
