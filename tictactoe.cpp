#include "tictactoe.h"
#include <iostream>

TicTacToe::TicTacToe(std::unique_ptr<Player> p1, std::unique_ptr<Player> p2) {
    board = std::vector<char>(9, ' ');
    players[0] = std::move(p1);
    players[1] = std::move(p2);
    winner = ' ';
}

void TicTacToe::printBoard() const {
    for (int i = 0; i < 9; ++i) {
        std::cout << (board[i] == ' ' ? std::to_string(i+1) : std::string(1, board[i]));
        if (i % 3 != 2) std::cout << " | ";
        else if (i != 8) std::cout << "\n---------\n";
    }
    std::cout << "\n";
}

bool TicTacToe::isWin(char mark) const {
    static const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // rows
        {0,3,6},{1,4,7},{2,5,8}, // cols
        {0,4,8},{2,4,6}          // diags
    };
    for (auto& w : wins) {
        if (board[w[0]] == mark && board[w[1]] == mark && board[w[2]] == mark)
            return true;
    }
    return false;
}

bool TicTacToe::isDraw() const {
    for (char c : board) if (c == ' ') return false;
    return !isWin('X') && !isWin('O');
}

void TicTacToe::play(bool showBoard) {
    char marks[2] = {'X', 'O'};
    int turn = 0;
    while (true) {
        if (showBoard) printBoard();
        int move = players[turn]->getMove(board, marks[turn]);
        if (move < 0 || move >= 9 || board[move] != ' ') {
            std::cout << "Invalid move by " << players[turn]->name() << ". Skipping turn.\n";
        } else {
            board[move] = marks[turn];
            if (isWin(marks[turn])) {
                winner = marks[turn];
                if (showBoard) printBoard();
                std::cout << players[turn]->name() << " (" << marks[turn] << ") wins!\n";
                return;
            }
            if (isDraw()) {
                winner = 'D';
                if (showBoard) printBoard();
                std::cout << "Draw!\n";
                return;
            }
        }
        turn = 1 - turn;
    }
}

char TicTacToe::getWinner() const { return winner; }
const std::vector<char>& TicTacToe::getBoard() const { return board; }
