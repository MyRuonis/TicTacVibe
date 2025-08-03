
#include "player.h"
#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <bits/stdc++.h>


// Robust minimax for NeverLoseAI
static int minimaxNeverLose(std::vector<char>& board, char aiMark, char current) {
    static const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (const auto& w : wins) {
        if (board[w[0]] != ' ' && board[w[0]] == board[w[1]] && board[w[1]] == board[w[2]]) {
            if (board[w[0]] == aiMark) return 1; // win for AI
            else return -1; // loss for AI
        }
    }
    bool draw = true;
    for (char c : board) if (c == ' ') draw = false;
    if (draw) return 0;

    int best = (current == aiMark) ? -2 : 2;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            board[i] = current;
            int score = minimaxNeverLose(board, aiMark, (current == 'X' ? 'O' : 'X'));
            board[i] = ' ';
            if (current == aiMark) best = std::max(best, score);
            else best = std::min(best, score);
        }
    }
    return best;
}

int NeverLoseAI::getMove(const std::vector<char>& board, char mark) {
    // 1. Check for immediate win
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            std::vector<char> b = board;
            b[i] = mark;
            static const int wins[8][3] = {
                {0,1,2},{3,4,5},{6,7,8},
                {0,3,6},{1,4,7},{2,5,8},
                {0,4,8},{2,4,6}
            };
            for (const auto& w : wins) {
                if (b[w[0]] == mark && b[w[1]] == mark && b[w[2]] == mark) {
                    return i;
                }
            }
        }
    }
    // 2. Block opponent's immediate win
    char opp = (mark == 'X' ? 'O' : 'X');
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            std::vector<char> b = board;
            b[i] = opp;
            static const int wins[8][3] = {
                {0,1,2},{3,4,5},{6,7,8},
                {0,3,6},{1,4,7},{2,5,8},
                {0,4,8},{2,4,6}
            };
            for (const auto& w : wins) {
                if (b[w[0]] == opp && b[w[1]] == opp && b[w[2]] == opp) {
                    return i;
                }
            }
        }
    }
    // 3. Minimax with randomization among best moves
    int bestScore = -2;
    std::vector<int> bestMoves;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            std::vector<char> b = board;
            b[i] = mark;
            int score = minimaxNeverLose(b, mark, (mark == 'X' ? 'O' : 'X'));
            if (score > bestScore) {
                bestScore = score;
                bestMoves.clear();
                bestMoves.push_back(i);
            } else if (score == bestScore) {
                bestMoves.push_back(i);
            }
        }
    }
    if (!bestMoves.empty()) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, bestMoves.size()-1);
        return bestMoves[dis(gen)];
    }
    return -1;
}

// --- BestAI2 implementation ---
static int minimax2(std::vector<char>& board, char mark, char current, int depth) {
    static const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (const auto& w : wins) {
        if (board[w[0]] != ' ' && board[w[0]] == board[w[1]] && board[w[1]] == board[w[2]]) {
            if (board[w[0]] == mark) return 10 - depth; // prefer faster win
            else return depth - 10; // prefer slower loss
        }
    }
    bool draw = true;
    for (char c : board) if (c == ' ') draw = false;
    if (draw) return 0;

    int best = (current == mark) ? -100 : 100;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            board[i] = current;
            int score = minimax2(board, mark, (current == 'X' ? 'O' : 'X'), depth + 1);
            board[i] = ' ';
            if (current == mark) best = std::max(best, score);
            else best = std::min(best, score);
        }
    }
    return best;
}

int BestAI2::getMove(const std::vector<char>& board, char mark) {
    int bestScore = -1000;
    int bestMove = -1;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            std::vector<char> b = board;
            b[i] = mark;
            int score = minimax2(b, mark, (mark == 'X' ? 'O' : 'X'), 1);
            score = -score; // maximize for self
            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
    }
    return bestMove;
}

// Helper functions for BestAI (must be outside any function)
static char opponent(char mark) { return mark == 'X' ? 'O' : 'X'; }

static int checkWinner(const std::vector<char>& board) {
    static const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (const auto& w : wins) {
        if (board[w[0]] != ' ' && board[w[0]] == board[w[1]] && board[w[1]] == board[w[2]])
            return board[w[0]] == 'X' ? 1 : -1;
    }
    for (char c : board) if (c == ' ') return 0; // not finished
    return 2; // draw
}

static int minimax(std::vector<char>& board, char mark, bool maximizing) {
    int result = checkWinner(board);
    if (result == 1) return maximizing ? -1 : 1; // X wins
    if (result == -1) return maximizing ? 1 : -1; // O wins
    if (result == 2) return 0; // draw

    int best = maximizing ? -2 : 2;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            board[i] = maximizing ? mark : opponent(mark);
            int score = minimax(board, mark, !maximizing);
            board[i] = ' ';
            if (maximizing) best = std::max(best, score);
            else best = std::min(best, score);
        }
    }
    return best;
}

int BestAI::getMove(const std::vector<char>& board, char mark) {
    int bestScore = -2;
    int bestMove = -1;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ') {
            std::vector<char> b = board;
            b[i] = mark;
            int score = minimax(b, mark, false);
            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
    }
    return bestMove;
}

int HumanPlayer::getMove(const std::vector<char>& board, char mark) {
    int move;
    while (true) {
        std::cout << "Player " << mark << ", enter your move (1-9): ";
        std::cin >> move;
        if (move >= 1 && move <= 9 && board[move-1] == ' ')
            return move-1;
        std::cout << "Invalid move. Try again.\n";
    }
}

int RandomAI::getMove(const std::vector<char>& board, char mark) {
    std::vector<int> moves;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ')
            moves.push_back(i);
    }
    if (moves.empty()) return -1;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, moves.size()-1);
    return moves[dis(gen)];
}

bool winCond(std::vector<char>& board, int changedBox) {
    int col = changedBox % 3;
    int row = changedBox / 3;

    if (board[col] == board[col + 3] && board[col] == board[col + 6])
        return true;
    if (board[row] == board[row + 1] && board[row] == board[row + 2])
        return true;

    // Check diagonals
    if (changedBox % 4 == 0 && board[0] == board[4] && board[4] == board[8]) // changedBox == 0 || changedBox == 4 || changedBox == 8
        return true;

    if (changedBox % 2 == 0 && changedBox % 8 != 0 && board[2] == board[4] && board[4] == board[6]) // changedBox == 2 || changedBox == 4 || changedBox == 6
        return true;

    return false;
}   

static std::pair<int, int> bestMove(std::vector<char>& board, char mark) {
    std::pair<int, int> optimal = {-1, -1};
    int moves = 0;
    char opp = mark == 'X' ? 'O' : 'X'; 
    for(int i = 0; i < board.size(); ++i) {
        if(board[i] != ' ')
            continue;
        
        ++moves;
        board[i] = mark;
        if(winCond(board, i))
            return std::make_pair(1, i);
        
        auto deeper = bestMove(board, opp);
        if (optimal.second == -1 || -deeper.first >= optimal.first) {
            optimal = {-deeper.first, i};
        }

        board[i] = ' ';
    }

    if(moves == 0)
        return std::make_pair(0, -1);
    
    return optimal;
}

int KristisAI_1::getMove(const std::vector<char>& board, char mark) {
    std::vector<char> b = board;
    auto move = bestMove(b, mark);
    //std::cout << "Expect " << move.first << '\n';
    return move.second;
}

bool winCond2(std::vector<char>& board, int changedBox) {
    int col = changedBox % 3;
    int row = changedBox / 3;

    if (board[col] == board[col + 3] && board[col] == board[col + 6])
        return true;
    if (board[row * 3] == board[row * 3 + 1] && board[row * 3] == board[row * 3 + 2])
        return true;

    // Check diagonals
    if (changedBox % 4 == 0 && board[0] == board[4] && board[4] == board[8]) // changedBox == 0 || changedBox == 4 || changedBox == 8
        return true;

    if (changedBox % 2 == 0 && changedBox % 8 != 0 && board[2] == board[4] && board[4] == board[6]) // changedBox == 2 || changedBox == 4 || changedBox == 6
        return true;

    return false;
}   

static std::pair<int, int> bestMove2(std::vector<char>& board, char mark) {
    std::pair<int, int> optimal = {-1, -1};
    bool moved = false;
    char opp = mark == 'X' ? 'O' : 'X'; 
    for(int i = 0; i < board.size(); ++i) {
        if(board[i] != ' ')
            continue;
        
        moved = true;
        board[i] = mark;
        if(winCond2(board, i))
            return std::make_pair(1, i);
        
        auto deeper = bestMove2(board, opp);
        if (optimal.second == -1 || -deeper.first >= optimal.first) {
            optimal = {-deeper.first, i};
        }

        board[i] = ' ';
    }

    if(!moved)
        return std::make_pair(0, -1);
    
    return optimal;
}

int KristisAI_2::getMove(const std::vector<char>& board, char mark) {
    std::vector<char> b = board;
    auto move = bestMove2(b, mark);
    std::cout << "Expect " << move.first << " with " << move.second << '\n';
    return move.second;
}  

static std::pair<int, int> bestMove3(std::vector<char>& board, char mark) {
    std::pair<int, int> optimal = {-1, -1};
    bool moved = false;
    char opp = mark == 'X' ? 'O' : 'X'; 
    for(int i = 0; i < board.size(); ++i) {
        if(board[i] != ' ')
            continue;
        
        moved = true;
        board[i] = mark;
        if(winCond2(board, i)) {
            board[i] = ' ';
            return std::make_pair(1, i);
        }
        
        auto deeper = bestMove3(board, opp);
        if (optimal.second == -1 || -deeper.first >= optimal.first) {
            optimal = {-deeper.first, i};
        }

        board[i] = ' ';
    }

    if(!moved)
        return std::make_pair(0, -1);
    
    return optimal;
}

int KristisAI_3::getMove(const std::vector<char>& board, char mark) {
    std::vector<char> b = board;
    auto move = bestMove3(b, mark);
    return move.second;
}