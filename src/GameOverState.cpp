#include "GameOverState.h"

#include "PlayState.h"

#include "MenuState.h"

#include "Game.h"

#include "Renderer.h"

#include "InputHandler.h"

#include "Constants.h"

#include <memory>

GameOverState::GameOverState(Game* gameContext, bool leftWon, GameMode mode)
    : GameStateBase(gameContext), leftWon(leftWon), gameMode(mode), selectedOption(0) {
}

void GameOverState::enter() {
    selectedOption = 0;
}

void GameOverState::exit() {
}

void GameOverState::update(float ) {

}

void GameOverState::render(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int centerY = renderer.getHeight() / 2;

    if (leftWon) {
        renderer.drawText("PLAYER 1 WINS!", centerX - 110, centerY - 60, 40);
    } else {

        if (gameMode == GameMode::VS_AI) {
            renderer.drawText("AI WINS!", centerX - 70, centerY - 60, 40);
        } else {
            renderer.drawText("PLAYER 2 WINS!", centerX - 110, centerY - 60, 40);
        }
    }

    renderer.drawText("Press ENTER to continue",
                      centerX - 120, centerY + 40, 24);
}

void GameOverState::handleInput(const InputHandler& input) {

    if (input.isKeyJustPressed(SDL_SCANCODE_RETURN) ||
        input.isKeyJustPressed(SDL_SCANCODE_SPACE) ||
        input.isKeyJustPressed(SDL_SCANCODE_ESCAPE)) {
        game->changeState(std::make_unique<MenuState>(game));
    }
}
