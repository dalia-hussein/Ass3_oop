#pragma once

#include "BoardGame_Framework.h"
#include <vector>


class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int score_s = 0;   
    int score_u = 0;  

    bool board_full() const;
    int count_sus_through(int x, int y) const;  
    int score_of(char symbol) const;
    int opponent_score_of(char symbol) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score_s() const { return score_s; }
    int get_score_u() const { return score_u; }
};
