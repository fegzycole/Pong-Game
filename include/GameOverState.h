#ifndef GAMEOVERSTATE_H

#define GAMEOVERSTATE_H

#include "GameStateBase.h"

#include "Constants.h"

class GameOverState : public GameStateBase {
private:
    bool leftWon;
    GameMode gameMode;
    int selectedOption;

public:
    explicit GameOverState(Game* gameContext, bool leftWon, GameMode mode);

    void enter() override;
    void exit() override;
    void update(float deltaTime) override;
    void render(Renderer& renderer) override;
    void handleInput(const InputHandler& input) override;
};

#endif
