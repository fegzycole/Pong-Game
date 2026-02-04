#include "PauseState.h"

#include "PlayState.h"

#include "MenuState.h"

#include "Game.h"

#include "Renderer.h"

#include "InputHandler.h"

#include "Constants.h"

#include <memory>

PauseState::PauseState(Game* gameContext) : GameStateBase(gameContext), selectedOption(0) {
}

void PauseState::enter() {
    selectedOption = 0;
}

void PauseState::exit() {
}

void PauseState::update(float ) {

}

void PauseState::render(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int centerY = renderer.getHeight() / 2;

    renderer.drawText("PAUSED", centerX - 70, centerY - 120, 40);

    if (selectedOption == 0) {
        renderer.drawText("> RESUME <", centerX - 85, centerY - 10, 32);
    } else {
        renderer.drawText("  RESUME  ", centerX - 85, centerY - 10, 32);
    }

    if (selectedOption == 1) {
        renderer.drawText(">  MENU  <", centerX - 75, centerY + 40, 32);
    } else {
        renderer.drawText("   MENU   ", centerX - 75, centerY + 40, 32);
    }

    renderer.drawText("W/S - ENTER - ESC to resume",
                      centerX - 140, renderer.getHeight() - 60, 20);
}

void PauseState::handleInput(const InputHandler& input) {

    if (input.isKeyJustPressed(SDL_SCANCODE_UP) || input.isKeyJustPressed(SDL_SCANCODE_W)) {
        selectedOption = 0;
    }
    if (input.isKeyJustPressed(SDL_SCANCODE_DOWN) || input.isKeyJustPressed(SDL_SCANCODE_S)) {
        selectedOption = 1;
    }

    if (input.isKeyJustPressed(SDL_SCANCODE_RETURN) || input.isKeyJustPressed(SDL_SCANCODE_SPACE)) {
        if (selectedOption == 0) {

            game->resumeState();
        } else {

            game->changeState(std::make_unique<MenuState>(game));
        }
    }

    if (input.isKeyJustPressed(SDL_SCANCODE_ESCAPE)) {
        game->resumeState();
    }
}
