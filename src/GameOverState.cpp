#include "GameOverState.h"
#include "PlayState.h"
#include "MenuState.h"
#include "Game.h"
#include "Renderer.h"
#include "InputHandler.h"
#include "../include/Constants.h"
#include <memory>

GameOverState::GameOverState(Game* gameContext, bool playerWon)
    : GameStateBase(gameContext), playerWon(playerWon), selectedOption(0) {
}

void GameOverState::enter() {
    selectedOption = 0;
}

void GameOverState::exit() {
}

void GameOverState::update(float /*deltaTime*/) {
    // Game over is static, no update needed
}

void GameOverState::render(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int centerY = renderer.getHeight() / 2;

    // Draw winner text
    if (playerWon) {
        renderer.drawText("YOU WIN!", centerX - 75, centerY - 120, 40);
    } else {
        renderer.drawText("AI WINS!", centerX - 70, centerY - 120, 40);
    }

    // Draw "PLAY AGAIN" option (highlighted if selected)
    if (selectedOption == 0) {
        renderer.drawText("> PLAY AGAIN <", centerX - 115, centerY - 10, 32);
    } else {
        renderer.drawText("  PLAY AGAIN  ", centerX - 115, centerY - 10, 32);
    }

    // Draw "MENU" option (highlighted if selected)
    if (selectedOption == 1) {
        renderer.drawText(">   MENU   <", centerX - 90, centerY + 40, 32);
    } else {
        renderer.drawText("    MENU    ", centerX - 90, centerY + 40, 32);
    }

    // Draw instructions
    renderer.drawText("Arrow Keys or W/S - Press ENTER",
                      centerX - 160, renderer.getHeight() - 60, 20);
}

void GameOverState::handleInput(const InputHandler& input) {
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
            // Play again
            game->changeState(std::make_unique<PlayState>(game));
        } else {
            // Return to menu
            game->changeState(std::make_unique<MenuState>(game));
        }
    }
}
