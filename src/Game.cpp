#include "Game.h"

#include "Renderer.h"

#include "InputHandler.h"

#include "GameStateBase.h"

#include "MenuState.h"

#include "Constants.h"

#include <algorithm>

Game::Game()
    : renderer(nullptr), inputHandler(nullptr), currentState(nullptr),
      pausedState(nullptr), running(false), lastFrameTime(0), deltaTime(0.0f) {

    renderer = std::make_unique<Renderer>(
        Constants::SCREEN_WIDTH,
        Constants::SCREEN_HEIGHT,
        Constants::WINDOW_TITLE
    );

    inputHandler = std::make_unique<InputHandler>();

    currentState = std::make_unique<MenuState>(this);
    currentState->enter();
}

Game::~Game() = default;

void Game::run() {
    running = true;
    lastFrameTime = SDL_GetTicks();

    while (running) {
        calculateDeltaTime();

        inputHandler->update();

        if (inputHandler->isQuitRequested()) {
            running = false;
            continue;
        }

        if (currentState) {
            currentState->handleInput(*inputHandler);
            currentState->update(deltaTime);

            renderer->clear();
            currentState->render(*renderer);
            renderer->present();
        }
    }
}

void Game::changeState(std::unique_ptr<GameStateBase> newState) {
    if (currentState) {
        currentState->exit();
    }
    currentState = std::move(newState);
    if (currentState) {
        currentState->enter();
    }
}

void Game::pauseState(std::unique_ptr<GameStateBase> newState) {

    pausedState = std::move(currentState);

    currentState = std::move(newState);
    if (currentState) {
        currentState->enter();
    }
}

void Game::resumeState() {

    if (currentState) {
        currentState->exit();
    }

    if (pausedState) {
        currentState = std::move(pausedState);
        pausedState = nullptr;
    }
}

int Game::getScreenWidth() const {
    return renderer->getWidth();
}

int Game::getScreenHeight() const {
    return renderer->getHeight();
}

void Game::calculateDeltaTime() {
    Uint32 currentTime = SDL_GetTicks();
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;

    if (deltaTime > 0.05f) {
        deltaTime = 0.05f;
    }

    lastFrameTime = currentTime;
}
