#pragma once
#include <vector>
#include <memory>
#include "player.h"

class TicTacToe {
public:
    TicTacToe(std::unique_ptr<Player> p1, std::unique_ptr<Player> p2);
    void play(bool showBoard = true);
    char getWinner() const;
    const std::vector<char>& getBoard() const;
private:
    std::vector<char> board;
    std::unique_ptr<Player> players[2];
    char winner;
    void printBoard() const;
    bool isWin(char mark) const;
    bool isDraw() const;
};
