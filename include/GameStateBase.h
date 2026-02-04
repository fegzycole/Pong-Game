#ifndef GAMESTATEBASE_H
#define GAMESTATEBASE_H

class Game;
class Renderer;
class InputHandler;

class GameStateBase {
protected:
    Game* game;  // Non-owning pointer to game context

public:
    explicit GameStateBase(Game* gameContext);
    virtual ~GameStateBase() = default;

    virtual void enter() = 0;
    virtual void exit() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render(Renderer& renderer) = 0;
    virtual void handleInput(const InputHandler& input) = 0;
};

#endif // GAMESTATEBASE_H
