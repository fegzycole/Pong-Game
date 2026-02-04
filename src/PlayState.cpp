#include "../include/PlayState.h"
#include "../include/PauseState.h"
#include "../include/GameOverState.h"
#include "../include/Game.h"
#include "../include/Paddle.h"
#include "../include/Ball.h"
#include "../include/AI.h"
#include "../include/ScoreBoard.h"
#include "../include/CollisionDetector.h"
#include "../include/Renderer.h"
#include "../include/InputHandler.h"
#include "../include/Constants.h"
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

    // Create left paddle (Player 1)
    leftPaddle = std::make_unique<Paddle>(
        Constants::PADDLE_OFFSET,
        screenHeight / 2.0f - Constants::PADDLE_HEIGHT / 2.0f,
        Constants::PADDLE_WIDTH,
        Constants::PADDLE_HEIGHT,
        Constants::PADDLE_SPEED,
        screenHeight
    );

    // Create right paddle (AI or Player 2)
    rightPaddle = std::make_unique<Paddle>(
        screenWidth - Constants::PADDLE_OFFSET - Constants::PADDLE_WIDTH,
        screenHeight / 2.0f - Constants::PADDLE_HEIGHT / 2.0f,
        Constants::PADDLE_WIDTH,
        Constants::PADDLE_HEIGHT,
        Constants::PADDLE_SPEED,
        screenHeight
    );

    // Create ball
    ball = std::make_unique<Ball>(
        screenWidth / 2.0f,
        screenHeight / 2.0f,
        Constants::BALL_RADIUS
    );

    // Create AI only in VS_AI mode
    if (gameMode == GameMode::VS_AI) {
        ai = std::make_unique<AI>(
            Constants::AI_REACTION_TIME,
            Constants::AI_PREDICTION_ERROR,
            Constants::AI_MAX_SPEED,
            screenWidth,
            screenHeight
        );
    }

    // Create scoreboard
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
    // Handle serve delay
    if (waitingToServe) {
        serveTimer -= deltaTime;
        if (serveTimer <= 0) {
            serveBall();
            waitingToServe = false;
        }
        return;
    }

    // Update AI (only in VS_AI mode)
    if (gameMode == GameMode::VS_AI && ai) {
        ai->update(deltaTime, *ball, *rightPaddle);
    }

    // Update game objects
    leftPaddle->update(deltaTime);
    rightPaddle->update(deltaTime);
    ball->update(deltaTime);

    // Handle collisions
    handleCollisions();

    // Check scoring
    checkScoring();
}

void PlayState::render(Renderer& renderer) {
    // Draw center line
    drawCenterLine(renderer);

    // Draw game objects
    leftPaddle->render(renderer);
    rightPaddle->render(renderer);
    ball->render(renderer);

    // Draw scores
    drawScores(renderer);

    // Draw serve countdown if waiting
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
    // Pause game
    if (input.isKeyJustPressed(SDL_SCANCODE_ESCAPE)) {
        game->pauseState(std::make_unique<PauseState>(game));
        return;
    }

    // Player 1 movement (W/S keys)
    if (input.isKeyPressed(SDL_SCANCODE_W)) {
        leftPaddle->moveUp(1.0f / 60.0f);  // Assume 60 FPS for input
    }
    if (input.isKeyPressed(SDL_SCANCODE_S)) {
        leftPaddle->moveDown(1.0f / 60.0f);
    }

    // Player 2 movement (Arrow keys) - only in VS_PLAYER mode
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

    // Wall collisions
    if (CollisionDetector::checkBallTopWall(*ball)) {
        ball->reverseY();
        ball->setY(ball->getRadius());  // Prevent sticking
    }
    if (CollisionDetector::checkBallBottomWall(*ball, screenHeight)) {
        ball->reverseY();
        ball->setY(screenHeight - ball->getRadius());
    }

    // Paddle collisions
    if (CollisionDetector::checkBallPaddle(*ball, *leftPaddle)) {
        ball->reverseX();
        ball->increaseSpeed();

        // Add spin based on where ball hits paddle
        float paddleCenter = leftPaddle->getY() + leftPaddle->getHeight() / 2.0f;
        float hitPosition = (ball->getY() - paddleCenter) / (leftPaddle->getHeight() / 2.0f);
        ball->addSpin(hitPosition * Constants::MAX_SPIN_FACTOR);

        // Prevent sticking
        ball->setX(leftPaddle->getX() + leftPaddle->getWidth() + ball->getRadius() + 1);
    }

    if (CollisionDetector::checkBallPaddle(*ball, *rightPaddle)) {
        ball->reverseX();
        ball->increaseSpeed();

        // Add spin
        float paddleCenter = rightPaddle->getY() + rightPaddle->getHeight() / 2.0f;
        float hitPosition = (ball->getY() - paddleCenter) / (rightPaddle->getHeight() / 2.0f);
        ball->addSpin(hitPosition * Constants::MAX_SPIN_FACTOR);

        // Prevent sticking
        ball->setX(rightPaddle->getX() - ball->getRadius() - 1);
    }
}

void PlayState::checkScoring() {
    if (!ball->getIsServed()) return;

    int screenWidth = game->getScreenWidth();

    // Check if ball went off screen
    if (CollisionDetector::checkBallLeftBounds(*ball)) {
        // AI scores
        scoreBoard->incrementAI();
        resetRound();

        if (scoreBoard->hasWinner()) {
            // Transition to game over state
            game->changeState(std::make_unique<GameOverState>(game, scoreBoard->playerWon()));
        }
    } else if (CollisionDetector::checkBallRightBounds(*ball, screenWidth)) {
        // Player scores
        scoreBoard->incrementPlayer();
        resetRound();

        if (scoreBoard->hasWinner()) {
            // Transition to game over state
            game->changeState(std::make_unique<GameOverState>(game, scoreBoard->playerWon()));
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
    int digitSize = 40;  // Size for text display

    // Player score (left side - quarter from left edge)
    std::string playerScoreStr = std::to_string(scoreBoard->getPlayerScore());
    renderer.drawText(playerScoreStr, renderer.getWidth() / 4 - 10, scoreY, digitSize);

    // AI score (right side - three quarters from left edge)
    std::string aiScoreStr = std::to_string(scoreBoard->getAIScore());
    renderer.drawText(aiScoreStr, (renderer.getWidth() * 3) / 4 - 10, scoreY, digitSize);
}
