#pragma once

#include <deque>
#include <memory>
#include <utility>
#include <vector>
#include"BoardGame_Framework.h"

class InfinityBoard : public bgf :: Board<char>{
private:
    static constexpr int MAX_MARKS_ON_BOARD = 6;       
    std::deque<std::pair<int, int>> history;             
    bool has_line(char symbol) const;                  
public:
    InfinityBoard() : bgf :: Board<char>(3, 3, ' ') {}  
    bool update_board(const bgf :: Move<char>& move) override;
    bool is_win(const bgf :: Player<char>& player) const override;
    bool is_draw(const bgf :: Player<char>& player) const override;

    std::vector<bgf :: Move<char>> get_valid_moves(char symbol) const override;
};
