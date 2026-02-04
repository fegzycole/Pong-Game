#include "../include/MenuState.h"
#include "../include/PlayState.h"
#include "../include/Game.h"
#include "../include/Renderer.h"
#include "../include/InputHandler.h"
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
    renderer.drawText("PONG", centerX - 60, centerY - 140, 40);

    // Draw "VS AI" option (highlighted if selected)
    if (selectedOption == 0) {
        renderer.drawText(">  VS AI  <", centerX - 85, centerY - 30, 32);
    } else {
        renderer.drawText("   VS AI   ", centerX - 85, centerY - 30, 32);
    }

    // Draw "VS PLAYER" option (highlighted if selected)
    if (selectedOption == 1) {
        renderer.drawText("> VS PLAYER <", centerX - 110, centerY + 20, 32);
    } else {
        renderer.drawText("  VS PLAYER  ", centerX - 110, centerY + 20, 32);
    }

    // Draw "QUIT" option (highlighted if selected)
    if (selectedOption == 2) {
        renderer.drawText(">  QUIT  <", centerX - 75, centerY + 70, 32);
    } else {
        renderer.drawText("   QUIT   ", centerX - 75, centerY + 70, 32);
    }

    // Draw instructions
    renderer.drawText("Arrow Keys or W/S - Press ENTER",
                      centerX - 160, renderer.getHeight() - 60, 20);
}

void MenuState::handleInput(const InputHandler& input) {
    // Navigate menu
    if (input.isKeyJustPressed(SDL_SCANCODE_UP) || input.isKeyJustPressed(SDL_SCANCODE_W)) {
        selectedOption--;
        if (selectedOption < 0) selectedOption = 2;
    }
    if (input.isKeyJustPressed(SDL_SCANCODE_DOWN) || input.isKeyJustPressed(SDL_SCANCODE_S)) {
        selectedOption++;
        if (selectedOption > 2) selectedOption = 0;
    }

    // Select option
    if (input.isKeyJustPressed(SDL_SCANCODE_RETURN) || input.isKeyJustPressed(SDL_SCANCODE_SPACE)) {
        if (selectedOption == 0) {
            // Start game - VS AI
            game->changeState(std::make_unique<PlayState>(game, GameMode::VS_AI));
        } else if (selectedOption == 1) {
            // Start game - VS PLAYER
            game->changeState(std::make_unique<PlayState>(game, GameMode::VS_PLAYER));
        } else {
            // Quit
            game->quit();
        }
    }
}
