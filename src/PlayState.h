#ifndef PLAYSTATE_H
#define PLAYSTATE_H

#include "GameStateBase.h"
#include "../include/Constants.h"
#include <memory>
#include <random>

class Paddle;
class Ball;
class AI;
class ScoreBoard;

class PlayState : public GameStateBase {
private:
    GameMode gameMode;
    std::unique_ptr<Paddle> leftPaddle;
    std::unique_ptr<Paddle> rightPaddle;
    std::unique_ptr<Ball> ball;
    std::unique_ptr<AI> ai;
    std::unique_ptr<ScoreBoard> scoreBoard;

    float serveDelay;
    float serveTimer;
    bool waitingToServe;

    std::mt19937 randomGenerator;

public:
    explicit PlayState(Game* gameContext, GameMode mode);
    ~PlayState();

    void enter() override;
    void exit() override;
    void update(float deltaTime) override;
    void render(Renderer& renderer) override;
    void handleInput(const InputHandler& input) override;

private:
    void serveBall();
    void handleCollisions();
    void checkScoring();
    void resetRound();
    void drawCenterLine(Renderer& renderer);
    void drawScores(Renderer& renderer);
};

#endif // PLAYSTATE_H
