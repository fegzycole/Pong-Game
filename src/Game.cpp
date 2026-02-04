#include "../include/Game.h"
#include "../include/Renderer.h"
#include "../include/InputHandler.h"
#include "../include/GameStateBase.h"
#include "../include/MenuState.h"
#include "../include/Constants.h"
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

    // Start with menu state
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
    // Store current state (without exiting it)
    pausedState = std::move(currentState);

    // Switch to pause state
    currentState = std::move(newState);
    if (currentState) {
        currentState->enter();
    }
}

void Game::resumeState() {
    // Exit pause state
    if (currentState) {
        currentState->exit();
    }

    // Restore paused state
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
    deltaTime = (currentTime - lastFrameTime) / 1000.0f;  // Convert to seconds

    // Cap delta time to prevent spiral of death
    if (deltaTime > 0.05f) {
        deltaTime = 0.05f;
    }

    lastFrameTime = currentTime;
}
