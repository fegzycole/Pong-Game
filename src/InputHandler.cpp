#include "../include/InputHandler.h"

InputHandler::InputHandler() : keyboardState(nullptr), quitRequested(false) {
    keyboardState = SDL_GetKeyboardState(nullptr);
}

void InputHandler::update() {
    // Capture keys that are pressed RIGHT NOW into previousFrameKeys
    // This represents the state from the last frame
    previousFrameKeys.clear();
    if (keyboardState) {
        for (int i = 0; i < SDL_NUM_SCANCODES; ++i) {
            if (keyboardState[i]) {
                previousFrameKeys.insert(static_cast<SDL_Scancode>(i));
            }
        }
    }

    // Process SDL events
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quitRequested = true;
        }
    }

    // Get updated keyboard state for this frame
    keyboardState = SDL_GetKeyboardState(nullptr);
}

bool InputHandler::isKeyPressed(SDL_Scancode key) const {
    return keyboardState && keyboardState[key];
}

bool InputHandler::isKeyJustPressed(SDL_Scancode key) const {
    // Key is just pressed if it's pressed now AND wasn't pressed last frame
    bool pressedNow = isKeyPressed(key);
    bool pressedLastFrame = previousFrameKeys.find(key) != previousFrameKeys.end();
    return pressedNow && !pressedLastFrame;
}
