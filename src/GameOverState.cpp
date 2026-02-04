#include "../include/GameOverState.h"
#include "../include/PlayState.h"
#include "../include/MenuState.h"
#include "../include/Game.h"
#include "../include/Renderer.h"
#include "../include/InputHandler.h"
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
        renderer.drawText("PLAYER 1 WINS!", centerX - 110, centerY - 60, 40);
    } else {
        renderer.drawText("PLAYER 2 WINS!", centerX - 110, centerY - 60, 40);
    }

    // Draw instructions
    renderer.drawText("Press ENTER to continue",
                      centerX - 120, centerY + 40, 24);
}

void GameOverState::handleInput(const InputHandler& input) {
    // Return to menu on any key press
    if (input.isKeyJustPressed(SDL_SCANCODE_RETURN) ||
        input.isKeyJustPressed(SDL_SCANCODE_SPACE) ||
        input.isKeyJustPressed(SDL_SCANCODE_ESCAPE)) {
        game->changeState(std::make_unique<MenuState>(game));
    }
}
