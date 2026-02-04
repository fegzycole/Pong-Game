#include "../include/ScoreBoard.h"

ScoreBoard::ScoreBoard(int winScore)
    : playerScore(0), aiScore(0), winningScore(winScore) {
}

void ScoreBoard::reset() {
    playerScore = 0;
    aiScore = 0;
}

bool ScoreBoard::hasWinner() const {
    return playerScore >= winningScore || aiScore >= winningScore;
}
