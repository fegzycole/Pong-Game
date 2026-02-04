#ifndef GAME_H
#define GAME_H

#include <memory>
#include <SDL2/SDL.h>

class Renderer;
class InputHandler;
class GameStateBase;

class Game {
private:
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<InputHandler> inputHandler;
    std::unique_ptr<GameStateBase> currentState;
    std::unique_ptr<GameStateBase> pausedState;  // Store state when pausing

    bool running;
    Uint32 lastFrameTime;
    float deltaTime;

public:
    Game();
    ~Game();

    void run();
    void changeState(std::unique_ptr<GameStateBase> newState);
    void pauseState(std::unique_ptr<GameStateBase> newState);  // Push pause state
    void resumeState();  // Pop pause state
    void quit() { running = false; }

    Renderer& getRenderer() { return *renderer; }
    int getScreenWidth() const;
    int getScreenHeight() const;

private:
    void calculateDeltaTime();
};

#endif // GAME_H
