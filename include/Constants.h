#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <cstdint>

enum class GameMode {
    VS_AI,
    VS_PLAYER
};

namespace Constants {
    // Screen
    constexpr int SCREEN_WIDTH = 800;
    constexpr int SCREEN_HEIGHT = 600;
    constexpr const char* WINDOW_TITLE = "Pong";

    // Paddle
    constexpr float PADDLE_WIDTH = 15.0f;
    constexpr float PADDLE_HEIGHT = 80.0f;
    constexpr float PADDLE_SPEED = 400.0f;
    constexpr float PADDLE_OFFSET = 30.0f;  // Distance from edge

    // Ball
    constexpr float BALL_RADIUS = 8.0f;
    constexpr float BALL_BASE_SPEED = 300.0f;
    constexpr float BALL_MAX_SPEED = 600.0f;  // 2x base speed
    constexpr float BALL_SPEED_INCREMENT = 20.0f;
    constexpr float MAX_SPIN_FACTOR = 150.0f;

    // AI
    constexpr float AI_REACTION_TIME = 150.0f;  // milliseconds
    constexpr float AI_PREDICTION_ERROR = 50.0f;  // pixels
    constexpr float AI_MAX_SPEED = 0.85f;  // 85% of paddle speed

    // Game
    constexpr int WINNING_SCORE = 5;
    constexpr float SERVE_DELAY = 0.5f;  // seconds (reduced for better UX)

    // Colors (RGBA)
    namespace Colors {
        constexpr uint8_t BACKGROUND_R = 0;
        constexpr uint8_t BACKGROUND_G = 0;
        constexpr uint8_t BACKGROUND_B = 0;

        constexpr uint8_t FOREGROUND_R = 255;
        constexpr uint8_t FOREGROUND_G = 255;
        constexpr uint8_t FOREGROUND_B = 255;
    }
}

#endif // CONSTANTS_H
