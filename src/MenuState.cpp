#include "MenuState.h"

#include "PlayState.h"

#include "Game.h"

#include "Renderer.h"

#include "InputHandler.h"

#include "Constants.h"

#include <memory>

MenuState::MenuState(Game* gameContext) : GameStateBase(gameContext), selectedOption(0) {
}

void MenuState::enter() {
    selectedOption = 0;
}

void MenuState::exit() {
}

void MenuState::update(float ) {

}

void MenuState::render(Renderer& renderer) {
    int centerX = renderer.getWidth() / 2;
    int centerY = renderer.getHeight() / 2;

    renderer.drawText("PONG", centerX - 60, centerY - 140, 40);

    if (selectedOption == 0) {
        renderer.drawText(">  VS AI  <", centerX - 85, centerY - 30, 32);
    } else {
        renderer.drawText("   VS AI   ", centerX - 85, centerY - 30, 32);
    }

    if (selectedOption == 1) {
        renderer.drawText("> VS PLAYER <", centerX - 110, centerY + 20, 32);
    } else {
        renderer.drawText("  VS PLAYER  ", centerX - 110, centerY + 20, 32);
    }

    if (selectedOption == 2) {
        renderer.drawText(">  QUIT  <", centerX - 75, centerY + 70, 32);
    } else {
        renderer.drawText("   QUIT   ", centerX - 75, centerY + 70, 32);
    }

    renderer.drawText("Arrow Keys or W/S - Press ENTER",
                      centerX - 160, renderer.getHeight() - 60, 20);
}

void MenuState::handleInput(const InputHandler& input) {

    if (input.isKeyJustPressed(SDL_SCANCODE_UP) || input.isKeyJustPressed(SDL_SCANCODE_W)) {
        selectedOption--;
        if (selectedOption < 0) selectedOption = 2;
    }
    if (input.isKeyJustPressed(SDL_SCANCODE_DOWN) || input.isKeyJustPressed(SDL_SCANCODE_S)) {
        selectedOption++;
        if (selectedOption > 2) selectedOption = 0;
    }

    if (input.isKeyJustPressed(SDL_SCANCODE_RETURN) || input.isKeyJustPressed(SDL_SCANCODE_SPACE)) {
        if (selectedOption == 0) {

            game->changeState(std::make_unique<PlayState>(game, GameMode::VS_AI));
        } else if (selectedOption == 1) {

            game->changeState(std::make_unique<PlayState>(game, GameMode::VS_PLAYER));
        } else {

            game->quit();
        }
    }
}
