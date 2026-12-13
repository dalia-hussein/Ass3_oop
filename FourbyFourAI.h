#pragma once
#include "BoardGame_Framework.h"
#include <string>

// Smart computer player for 4x4 Tic-Tac-Toe using Minimax.
class FourbyFourAI : public bgf::Player<char>
{
public:
    FourbyFourAI(const std::string &name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int evaluate(const bgf::Board<char> &board) const;
    int minimax(const bgf::Board<char> &board, char currentSymbol, int depth, bool maximizing) const;
};