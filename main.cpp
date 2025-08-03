#include "tictactoe.h"
#include "player.h"
#include <iostream>
#include <memory>
#include <iomanip>


std::unique_ptr<Player> createPlayer(int choice) {
    switch (choice) {
        case 1: return std::make_unique<HumanPlayer>();
        case 2: return std::make_unique<RandomAI>();
        case 3: return std::make_unique<BestAI>();
        case 4: return std::make_unique<KristisAI_1>();
        case 5: return std::make_unique<BestAI2>();
        case 6: return std::make_unique<KristisAI_2>();
        case 7: return std::make_unique<KristisAI_3>();
        case 8: return std::make_unique<NeverLoseAI>();
        default: return nullptr;
    }
}


// Forward declaration for board printing
void printBoard(const std::vector<char>& board);

int main() {
    std::cout << "TicTacVibe: Console Tic-Tac-Toe\n";
    std::cout << "Select mode:\n1. Play/benchmark\n2. Rate all AIs\n> ";
    int mode;
    std::cin >> mode;
    if (mode == 2) {
        // --- AI rating mode ---
        const int numAIs = 7; // Exclude Human
        const int aiOffset = 2; // 2 = RandomAI, 3 = BestAI, ...
        const int gamesPerMatch = 100;
        std::string aiNames[numAIs+1];
        for (int i = 0; i < numAIs; ++i) {
            aiNames[i+1] = createPlayer(i+2)->name();
        }
        // Results: [ai][opponent][asX:0/asO:1][0:wins,1:losses,2:draws]
        int results[numAIs+1][numAIs+1][2][3] = {};
        for (int ai1 = 1; ai1 <= numAIs; ++ai1) {
            for (int ai2 = 1; ai2 <= numAIs; ++ai2) {
                if (ai1 == ai2) continue;
                for (int side = 0; side < 2; ++side) { // 0: ai1=X, 1: ai1=O
                    int xAlg = side == 0 ? ai1+1 : ai2+1;
                    int oAlg = side == 0 ? ai2+1 : ai1+1;
                    for (int g = 0; g < gamesPerMatch; ++g) {
                        std::unique_ptr<Player> p1 = createPlayer(xAlg);
                        std::unique_ptr<Player> p2 = createPlayer(oAlg);
                        TicTacToe game(std::move(p1), std::move(p2));
                        game.play(false); // never show board
                        char winner = game.getWinner();
                        if (side == 0) {
                            if (winner == 'X') results[ai1][ai2][0][0]++;
                            else if (winner == 'O') results[ai1][ai2][0][1]++;
                            else results[ai1][ai2][0][2]++;
                        } else {
                            if (winner == 'O') results[ai1][ai2][1][0]++;
                            else if (winner == 'X') results[ai1][ai2][1][1]++;
                            else results[ai1][ai2][1][2]++;
                        }
                    }
                }
            }
        }
        // Print rating table
        std::cout << "\nAI Rating Table (" << gamesPerMatch << " games per matchup, both sides):\n";
        std::cout << "AI Name           | W   | L   | D   | Win%  |\n";
        std::cout << "------------------+-----+-----+-----+-------+\n";
        for (int ai = 1; ai <= numAIs; ++ai) {
            int totalW = 0, totalL = 0, totalD = 0;
            for (int opp = 1; opp <= numAIs; ++opp) {
                if (ai == opp) continue;
                for (int side = 0; side < 2; ++side) {
                    totalW += results[ai][opp][side][0];
                    totalL += results[ai][opp][side][1];
                    totalD += results[ai][opp][side][2];
                }
            }
            int total = totalW + totalL + totalD;
            double winPct = total ? (100.0 * totalW / total) : 0.0;
            std::cout << std::left << std::setw(18) << aiNames[ai] << "| "
                      << std::setw(4) << totalW << "| "
                      << std::setw(4) << totalL << "| "
                      << std::setw(4) << totalD << "| "
                      << std::fixed << std::setprecision(2) << std::setw(6) << winPct << "|\n";
        }
        std::cout << "\nLegend: W = wins, L = losses, D = draws, Win% = win rate across all matchups.\n";
        return 0;
    }
    // ...existing code for normal play/benchmark mode...
    std::cout << "Select player 1 algorithm:\n1. Human\n2. RandomAI\n3. BestAI\n4. KristisAI_1\n5. BestAI2\n6. KristisAI_2\n7. KristisAI_3\n8. NeverLoseAI\n> ";
    int p1alg;
    std::cin >> p1alg;
    std::cout << "Select player 2 algorithm:\n1. Human\n2. RandomAI\n3. BestAI\n4. KristisAI_1\n5. BestAI2\n6. KristisAI_2\n7. KristisAI_3\n8. NeverLoseAI\n> ";
    int p2alg;
    std::cin >> p2alg;
    std::cout << "How many games to run? (1 for single game): ";
    int n;
    std::cin >> n;
    int xWins = 0, oWins = 0, draws = 0;
    for (int i = 0; i < n; ++i) {
        int firstAlg = (i % 2 == 0) ? p1alg : p2alg;
        int secondAlg = (i % 2 == 0) ? p2alg : p1alg;
        std::unique_ptr<Player> p1 = createPlayer(firstAlg);
        std::unique_ptr<Player> p2 = createPlayer(secondAlg);
        TicTacToe game(std::move(p1), std::move(p2));
        bool humanPlaying = (firstAlg == 1 || secondAlg == 1);
        game.play(humanPlaying);
        char winner = game.getWinner();
        // If sides were swapped, swap win counters
        if (i % 2 == 0) {
            if (winner == 'X') ++xWins;
            else if (winner == 'O') ++oWins;
            else ++draws;
        } else {
            if (winner == 'X') ++oWins;
            else if (winner == 'O') ++xWins;
            else ++draws;
        }
    }
    if (n > 1) {
        // Get player names for reporting
        std::unique_ptr<Player> p1name = createPlayer(p1alg);
        std::unique_ptr<Player> p2name = createPlayer(p2alg);
        std::cout << "\nResults after " << n << " games:\n";
        std::cout << "Player 1 (X): " << p1name->name() << "\n";
        std::cout << "Player 2 (O): " << p2name->name() << "\n";
        std::cout << "Player 1 (X) wins: " << xWins << "\n";
        std::cout << "Player 2 (O) wins: " << oWins << "\n";
        std::cout << "Draws: " << draws << "\n";
    }
    return 0;
}

// Simple board printer for main
void printBoard(const std::vector<char>& board) {
    for (int i = 0; i < 9; ++i) {
        std::cout << (board[i] == ' ' ? std::to_string(i+1) : std::string(1, board[i]));
        if (i % 3 != 2) std::cout << " | ";
        else if (i != 8) std::cout << "\n---------\n";
    }
    std::cout << "\n";
}
