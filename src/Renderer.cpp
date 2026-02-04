#include "../include/Renderer.h"
#include "../include/Constants.h"
#include <stdexcept>
#include <cmath>

Renderer::Renderer(int width, int height, const std::string &title)
    : window(nullptr), renderer(nullptr), font(nullptr), screenWidth(width), screenHeight(height)
{

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        throw std::runtime_error("SDL initialization failed: " + std::string(SDL_GetError()));
    }

    if (TTF_Init() < 0)
    {
        SDL_Quit();
        throw std::runtime_error("TTF initialization failed: " + std::string(TTF_GetError()));
    }

    window = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_SHOWN);

    if (!window)
    {
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error("Window creation failed: " + std::string(SDL_GetError()));
    }

    renderer = SDL_CreateRenderer(window, -1,
                                  SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!renderer)
    {
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error("Renderer creation failed: " + std::string(SDL_GetError()));
    }

    // Try to load a system font (monospace for retro look) - default size 32
    const char *fontPaths[] = {
        "/System/Library/Fonts/Monaco.ttf",                    // macOS
        "/System/Library/Fonts/Supplemental/Courier New.ttf",  // macOSfor
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", // Linux
        "/usr/share/fonts/TTF/DejaVuSansMono.ttf",             // Linux
        "C:\\Windows\\Fonts\\cour.ttf"                         // Windows
    };

    for (const char *path : fontPaths)
    {
        font = TTF_OpenFont(path, 32); // Default size, will be scaled in drawText
        if (font)
            break;
    }

    if (!font)
    {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        throw std::runtime_error("Failed to load any system font");
    }
}

Renderer::~Renderer()
{
    if (font)
        TTF_CloseFont(font);
    if (renderer)
        SDL_DestroyRenderer(renderer);
    if (window)
        SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}

void Renderer::clear()
{
    SDL_SetRenderDrawColor(renderer,
                           Constants::Colors::BACKGROUND_R,
                           Constants::Colors::BACKGROUND_G,
                           Constants::Colors::BACKGROUND_B,
                           255);
    SDL_RenderClear(renderer);
}

void Renderer::present()
{
    SDL_RenderPresent(renderer);
}

void Renderer::drawRect(float x, float y, float w, float h,
                        uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_Rect rect = {
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(w),
        static_cast<int>(h)};
    SDL_RenderFillRect(renderer, &rect);
}

void Renderer::drawCircle(float x, float y, float radius,
                          uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);

    // Midpoint circle algorithm
    int centerX = static_cast<int>(x);
    int centerY = static_cast<int>(y);
    int rad = static_cast<int>(radius);

    for (int w = 0; w < rad * 2; w++)
    {
        for (int h = 0; h < rad * 2; h++)
        {
            int dx = rad - w;
            int dy = rad - h;
            if ((dx * dx + dy * dy) <= (rad * rad))
            {
                SDL_RenderDrawPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

void Renderer::drawLine(float x1, float y1, float x2, float y2,
                        uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderDrawLine(renderer,
                       static_cast<int>(x1),
                       static_cast<int>(y1),
                       static_cast<int>(x2),
                       static_cast<int>(y2));
}

void Renderer::drawText(const std::string &text, int x, int y, int size)
{
    if (!font || text.empty())
        return;

    // Create surface from text
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, text.c_str(), color);

    if (!surface)
    {
        return; // Failed to render text
    }

    // Create texture from surface
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture)
    {
        return; // Failed to create texture
    }

    // Get texture dimensions and scale based on requested size
    int texW = 0;
    int texH = 0;
    SDL_QueryTexture(texture, nullptr, nullptr, &texW, &texH);

    // Scale based on size parameter (32 is base size)
    float scale = size / 32.0f;
    int scaledW = static_cast<int>(texW * scale);
    int scaledH = static_cast<int>(texH * scale);

    // Render texture with scaling
    SDL_Rect dstRect = {x, y, scaledW, scaledH};
    SDL_RenderCopy(renderer, texture, nullptr, &dstRect);

    // Clean up
    SDL_DestroyTexture(texture);
}
