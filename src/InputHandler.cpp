#include "InputHandler.h"

InputHandler::InputHandler() : keyboardState(nullptr), quitRequested(false) {
    keyboardState = SDL_GetKeyboardState(nullptr);
}

void InputHandler::update() {

    previousFrameKeys.clear();
    if (keyboardState) {
        for (int i = 0; i < SDL_NUM_SCANCODES; ++i) {
            if (keyboardState[i]) {
                previousFrameKeys.insert(static_cast<SDL_Scancode>(i));
            }
        }
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quitRequested = true;
        }
    }

    keyboardState = SDL_GetKeyboardState(nullptr);
}

bool InputHandler::isKeyPressed(SDL_Scancode key) const {
    return keyboardState && keyboardState[key];
}

bool InputHandler::isKeyJustPressed(SDL_Scancode key) const {

    bool pressedNow = isKeyPressed(key);
    bool pressedLastFrame = previousFrameKeys.find(key) != previousFrameKeys.end();
    return pressedNow && !pressedLastFrame;
}
