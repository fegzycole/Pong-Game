#ifndef GAMEOVERSTATE_H
#define GAMEOVERSTATE_H

#include "GameStateBase.h"

class GameOverState : public GameStateBase {
private:
    bool playerWon;
    int selectedOption;  // 0 = Play Again, 1 = Menu

public:
    explicit GameOverState(Game* gameContext, bool playerWon);

    void enter() override;
    void exit() override;
    void update(float deltaTime) override;
    void render(Renderer& renderer) override;
    void handleInput(const InputHandler& input) override;
};

#endif // GAMEOVERSTATE_H
