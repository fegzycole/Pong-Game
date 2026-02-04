#include "ScoreBoard.h"

ScoreBoard::ScoreBoard(int winScore)
    : leftScore(0), rightScore(0), winningScore(winScore) {
}

void ScoreBoard::reset() {
    leftScore = 0;
    rightScore = 0;
}

bool ScoreBoard::hasWinner() const {
    return leftScore >= winningScore || rightScore >= winningScore;
}
