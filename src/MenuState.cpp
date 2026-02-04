#include "MenuState.h"
#include "PlayState.h"
#include "Game.h"
#include "Renderer.h"
#include "InputHandler.h"
#include "../include/Constants.h"
#include <memory>

MenuState::MenuState(Game* gameContext) : GameStateBase(gameContext), selectedOption(0) {
}

void MenuState::enter() {
    selectedOption = 0;
}

void MenuState::exit() {
}

void MenuState::update(float /*deltaTime*/) {
    // Menu is static, no update needed
}

void MenuState::render(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int centerY = renderer.getHeight() / 2;

    // Draw title "PONG"
    renderer.drawText("PONG", centerX - 60, centerY - 120, 40);

    // Draw "START" option (highlighted if selected)
    if (selectedOption == 0) {
        renderer.drawText("> START <", centerX - 75, centerY - 10, 32);
    } else {
        renderer.drawText("  START  ", centerX - 75, centerY - 10, 32);
    }

    // Draw "QUIT" option (highlighted if selected)
    if (selectedOption == 1) {
        renderer.drawText(">  QUIT  <", centerX - 75, centerY + 40, 32);
    } else {
        renderer.drawText("   QUIT   ", centerX - 75, centerY + 40, 32);
    }

    // Draw instructions
    renderer.drawText("Arrow Keys or W/S - Press ENTER",
                      centerX - 160, renderer.getHeight() - 60, 20);
}

void MenuState::handleInput(const InputHandler& input) {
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
            // Start game
            game->changeState(std::make_unique<PlayState>(game));
        } else {
            // Quit
            game->quit();
        }
    }
}
