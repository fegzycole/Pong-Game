#include "PlayState.h"

#include "PauseState.h"

#include "GameOverState.h"

#include "Game.h"

#include "Paddle.h"

#include "Ball.h"

#include "AI.h"

#include "ScoreBoard.h"

#include "CollisionDetector.h"

#include "Renderer.h"

#include "InputHandler.h"

#include "Constants.h"

#include <random>

#include <string>

PlayState::PlayState(Game* gameContext, GameMode mode)
    : GameStateBase(gameContext),
      gameMode(mode),
      serveDelay(Constants::SERVE_DELAY),
      serveTimer(0.0f),
      waitingToServe(false),
      randomGenerator(std::random_device()()) {

    int screenWidth = game->getScreenWidth();
    int screenHeight = game->getScreenHeight();

    leftPaddle = std::make_unique<Paddle>(
        Constants::PADDLE_OFFSET,
        screenHeight / 2.0f - Constants::PADDLE_HEIGHT / 2.0f,
        Constants::PADDLE_WIDTH,
        Constants::PADDLE_HEIGHT,
        Constants::PADDLE_SPEED,
        screenHeight
    );

    rightPaddle = std::make_unique<Paddle>(
        screenWidth - Constants::PADDLE_OFFSET - Constants::PADDLE_WIDTH,
        screenHeight / 2.0f - Constants::PADDLE_HEIGHT / 2.0f,
        Constants::PADDLE_WIDTH,
        Constants::PADDLE_HEIGHT,
        Constants::PADDLE_SPEED,
        screenHeight
    );

    ball = std::make_unique<Ball>(
        screenWidth / 2.0f,
        screenHeight / 2.0f,
        Constants::BALL_RADIUS
    );

    if (gameMode == GameMode::VS_AI) {
        ai = std::make_unique<AI>(
            Constants::AI_REACTION_TIME,
            Constants::AI_PREDICTION_ERROR,
            Constants::AI_MAX_SPEED,
            screenWidth,
            screenHeight
        );
    }

    scoreBoard = std::make_unique<ScoreBoard>(Constants::WINNING_SCORE);
}

PlayState::~PlayState() = default;

void PlayState::enter() {
    serveTimer = serveDelay;
    waitingToServe = true;
}

void PlayState::exit() {
}

void PlayState::update(float deltaTime) {

    if (waitingToServe) {
        serveTimer -= deltaTime;
        if (serveTimer <= 0) {
            serveBall();
            waitingToServe = false;
        }
        return;
    }

    if (gameMode == GameMode::VS_AI && ai) {
        ai->update(deltaTime, *ball, *rightPaddle);
    }

    leftPaddle->update(deltaTime);
    rightPaddle->update(deltaTime);
    ball->update(deltaTime);

    handleCollisions();

    checkScoring();
}

void PlayState::render(Renderer& renderer) {

    drawCenterLine(renderer);

    leftPaddle->render(renderer);
    rightPaddle->render(renderer);
    ball->render(renderer);

    drawScores(renderer);

    if (waitingToServe) {
        int centerX = renderer.getWidth() / 2;
        int centerY = renderer.getHeight() / 2;
        renderer.drawRect(centerX - 20, centerY - 20, 40, 40,
                          Constants::Colors::FOREGROUND_R,
                          Constants::Colors::FOREGROUND_G,
                          Constants::Colors::FOREGROUND_B);
    }
}

void PlayState::handleInput(const InputHandler& input) {

    if (input.isKeyJustPressed(SDL_SCANCODE_ESCAPE)) {
        game->pauseState(std::make_unique<PauseState>(game));
        return;
    }

    if (input.isKeyPressed(SDL_SCANCODE_W)) {
        leftPaddle->moveUp(1.0f / 60.0f);
    }
    if (input.isKeyPressed(SDL_SCANCODE_S)) {
        leftPaddle->moveDown(1.0f / 60.0f);
    }

    if (gameMode == GameMode::VS_PLAYER) {
        if (input.isKeyPressed(SDL_SCANCODE_UP)) {
            rightPaddle->moveUp(1.0f / 60.0f);
        }
        if (input.isKeyPressed(SDL_SCANCODE_DOWN)) {
            rightPaddle->moveDown(1.0f / 60.0f);
        }
    }
}

void PlayState::serveBall() {
    std::uniform_int_distribution<> dirDist(0, 1);
    std::uniform_real_distribution<> angleDist(-30.0f, 30.0f);

    bool toLeft = dirDist(randomGenerator) == 0;
    float angle = angleDist(randomGenerator);

    ball->serve(toLeft, angle);
}

void PlayState::handleCollisions() {
    if (!ball->getIsServed()) return;

    int screenHeight = game->getScreenHeight();

    if (CollisionDetector::checkBallTopWall(*ball)) {
        ball->reverseY();
        ball->setY(ball->getRadius());
    }
    if (CollisionDetector::checkBallBottomWall(*ball, screenHeight)) {
        ball->reverseY();
        ball->setY(screenHeight - ball->getRadius());
    }

    if (CollisionDetector::checkBallPaddle(*ball, *leftPaddle)) {
        ball->reverseX();
        ball->increaseSpeed();

        float paddleCenter = leftPaddle->getY() + leftPaddle->getHeight() / 2.0f;
        float hitPosition = (ball->getY() - paddleCenter) / (leftPaddle->getHeight() / 2.0f);
        ball->addSpin(hitPosition * Constants::MAX_SPIN_FACTOR);

        ball->setX(leftPaddle->getX() + leftPaddle->getWidth() + ball->getRadius() + 1);
    }

    if (CollisionDetector::checkBallPaddle(*ball, *rightPaddle)) {
        ball->reverseX();
        ball->increaseSpeed();

        float paddleCenter = rightPaddle->getY() + rightPaddle->getHeight() / 2.0f;
        float hitPosition = (ball->getY() - paddleCenter) / (rightPaddle->getHeight() / 2.0f);
        ball->addSpin(hitPosition * Constants::MAX_SPIN_FACTOR);

        ball->setX(rightPaddle->getX() - ball->getRadius() - 1);
    }
}

void PlayState::checkScoring() {
    if (!ball->getIsServed()) return;

    int screenWidth = game->getScreenWidth();

    if (CollisionDetector::checkBallLeftBounds(*ball)) {

        scoreBoard->incrementRight();
        resetRound();

        if (scoreBoard->hasWinner()) {

            game->changeState(std::make_unique<GameOverState>(game, scoreBoard->leftWon(), gameMode));
        }
    } else if (CollisionDetector::checkBallRightBounds(*ball, screenWidth)) {

        scoreBoard->incrementLeft();
        resetRound();

        if (scoreBoard->hasWinner()) {

            game->changeState(std::make_unique<GameOverState>(game, scoreBoard->leftWon(), gameMode));
        }
    }
}

void PlayState::resetRound() {
    ball->reset();
    leftPaddle->reset();
    rightPaddle->reset();
    if (gameMode == GameMode::VS_AI && ai) {
        ai->reset();
    }
    serveTimer = serveDelay;
    waitingToServe = true;
}

void PlayState::drawCenterLine(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int dashHeight = 10;
    int dashGap = 10;

    for (int y = 0; y < renderer.getHeight(); y += dashHeight + dashGap) {
        renderer.drawRect(centerX - 2, y, 4, dashHeight,
                          Constants::Colors::FOREGROUND_R,
                          Constants::Colors::FOREGROUND_G,
                          Constants::Colors::FOREGROUND_B);
    }
}

void PlayState::drawScores(Renderer& renderer) {
    int scoreY = 20;
    int digitSize = 40;

    std::string leftScoreStr = std::to_string(scoreBoard->getLeftScore());
    renderer.drawText(leftScoreStr, renderer.getWidth() / 4 - 10, scoreY, digitSize);

    std::string rightScoreStr = std::to_string(scoreBoard->getRightScore());
    renderer.drawText(rightScoreStr, (renderer.getWidth() * 3) / 4 - 10, scoreY, digitSize);
}
