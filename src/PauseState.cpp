#include "../include/PauseState.h"
#include "../include/PlayState.h"
#include "../include/MenuState.h"
#include "../include/Game.h"
#include "../include/Renderer.h"
#include "../include/InputHandler.h"
#include "../include/Constants.h"
#include <memory>

PauseState::PauseState(Game* gameContext) : GameStateBase(gameContext), selectedOption(0) {
}

void PauseState::enter() {
    selectedOption = 0;
}

void PauseState::exit() {
}

void PauseState::update(float /*deltaTime*/) {
    // Pause is static, no update needed
}

void PauseState::render(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int centerY = renderer.getHeight() / 2;

    // Draw "PAUSED" text
    renderer.drawText("PAUSED", centerX - 70, centerY - 120, 40);

    // Draw "RESUME" option (highlighted if selected)
    if (selectedOption == 0) {
        renderer.drawText("> RESUME <", centerX - 85, centerY - 10, 32);
    } else {
        renderer.drawText("  RESUME  ", centerX - 85, centerY - 10, 32);
    }

    // Draw "MENU" option (highlighted if selected)
    if (selectedOption == 1) {
        renderer.drawText(">  MENU  <", centerX - 75, centerY + 40, 32);
    } else {
        renderer.drawText("   MENU   ", centerX - 75, centerY + 40, 32);
    }

    // Draw instructions
    renderer.drawText("W/S - ENTER - ESC to resume",
                      centerX - 140, renderer.getHeight() - 60, 20);
}

void PauseState::handleInput(const InputHandler& input) {
    // Navigate menu
    if (input.isKeyJustPressed(SDL_SCANCODE_UP) || input.isKeyJustPressed(SDL_SCANCODE_W)) {
        selectedOption = 0;
    }
    if (input.isKeyJustPressed(SDL_SCANCODE_DOWN) || input.isKeyJustPressed(SDL_SCANCODE_S)) {
        selectedOption = 1;
    }

    // Select option
    if (input.isKeyJustPressed(SDL_SCANCODE_RETURN) || input.isKeyJustPressed(SDL_SCANCODE_SPACE)) {
        if (selectedOption == 0) {
            // Resume game
            game->resumeState();
        } else {
            // Return to menu (clears paused state)
            game->changeState(std::make_unique<MenuState>(game));
        }
    }

    // Quick resume with ESC
    if (input.isKeyJustPressed(SDL_SCANCODE_ESCAPE)) {
        game->resumeState();
    }
}
