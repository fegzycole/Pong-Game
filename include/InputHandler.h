#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <SDL2/SDL.h>
#include <unordered_set>

class InputHandler {
private:
    const uint8_t* keyboardState;
    bool quitRequested;
    std::unordered_set<SDL_Scancode> previousFrameKeys;

public:
    InputHandler();

    void update();
    bool isKeyPressed(SDL_Scancode key) const;
    bool isKeyJustPressed(SDL_Scancode key) const;
    bool isQuitRequested() const { return quitRequested; }
    void clearQuit() { quitRequested = false; }
};

#endif // INPUTHANDLER_H
