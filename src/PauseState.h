#ifndef PAUSESTATE_H
#define PAUSESTATE_H

#include "GameStateBase.h"

class PauseState : public GameStateBase {
private:
    int selectedOption;  // 0 = Resume, 1 = Menu

public:
    explicit PauseState(Game* gameContext);

    void enter() override;
    void exit() override;
    void update(float deltaTime) override;
    void render(Renderer& renderer) override;
    void handleInput(const InputHandler& input) override;
};

#endif // PAUSESTATE_H
