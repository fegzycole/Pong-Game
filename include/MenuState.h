#ifndef MENUSTATE_H
#define MENUSTATE_H

#include "GameStateBase.h"

class MenuState : public GameStateBase {
private:
    int selectedOption;  // 0 = Start, 1 = Quit

public:
    explicit MenuState(Game* gameContext);

    void enter() override;
    void exit() override;
    void update(float deltaTime) override;
    void render(Renderer& renderer) override;
    void handleInput(const InputHandler& input) override;
};

#endif // MENUSTATE_H
