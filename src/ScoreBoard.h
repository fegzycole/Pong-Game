#ifndef SCOREBOARD_H
#define SCOREBOARD_H

class ScoreBoard {
private:
    int playerScore;
    int aiScore;
    int winningScore;

public:
    ScoreBoard(int winScore);

    void incrementPlayer() { playerScore++; }
    void incrementAI() { aiScore++; }
    void reset();

    int getPlayerScore() const { return playerScore; }
    int getAIScore() const { return aiScore; }
    bool hasWinner() const;
    bool playerWon() const { return playerScore >= winningScore; }
};

#endif // SCOREBOARD_H
