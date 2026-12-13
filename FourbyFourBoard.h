#pragma once
#include "BoardGame_Framework.h"
class FourbyFour : public bgf::Board<char>
{
public:
    FourbyFour();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // Returns a copy of the board so the AI can try moves on it.
    std::unique_ptr<bgf::Board<char>> clone() const override
    {
        return std::make_unique<FourbyFour>(*this);
    }
};