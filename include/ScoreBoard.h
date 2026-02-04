#ifndef SCOREBOARD_H

#define SCOREBOARD_H

class ScoreBoard {
private:
    int leftScore;
    int rightScore;
    int winningScore;

public:
    ScoreBoard(int winScore);

    void incrementLeft() { leftScore++; }
    void incrementRight() { rightScore++; }
    void reset();

    int getLeftScore() const { return leftScore; }
    int getRightScore() const { return rightScore; }
    bool hasWinner() const;
    bool leftWon() const { return leftScore >= winningScore; }
};

#endif
