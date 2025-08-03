
#pragma once
#include <vector>
#include <string>

class Player {
public:
    virtual ~Player() = default;
    virtual int getMove(const std::vector<char>& board, char mark) = 0;
    virtual std::string name() const = 0;
};

class HumanPlayer : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "Human"; }
};


class RandomAI : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "RandomAI"; }
};

class BestAI : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "BestAI"; }
};

class KristisAI_1 : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "KristisAI_1"; }
};

class BestAI2 : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "BestAI2"; }
};

class KristisAI_2 : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "KristisAI_2"; }
};

class KristisAI_3 : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "KristisAI_3"; }
};

class NeverLoseAI : public Player {
public:
    int getMove(const std::vector<char>& board, char mark) override;
    std::string name() const override { return "NeverLoseAI"; }
};