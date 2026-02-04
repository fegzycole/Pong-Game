#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

class Renderer {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    int screenWidth;
    int screenHeight;

public:
    Renderer(int width, int height, const std::string& title);
    ~Renderer();

    // Delete copy constructor and assignment (non-copyable)
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void clear();
    void present();

    void drawRect(float x, float y, float w, float h,
                  uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
    void drawCircle(float x, float y, float radius,
                    uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
    void drawLine(float x1, float y1, float x2, float y2,
                  uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
    void drawText(const std::string& text, int x, int y, int size);

    int getWidth() const { return screenWidth; }
    int getHeight() const { return screenHeight; }
};

#endif // RENDERER_H
