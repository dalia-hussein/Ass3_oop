#pragma once
#include <set>
#include <string>
#include <vector>
#include "BoardGame_Framework.h"

class WordBoard : public bgf::Board<char> {
private:
    static constexpr int MAX_MOVES = 9;
    static constexpr bool CHECK_REVERSE = false;    

    std::set<std::string> dictionary;               
    bool is_word(const std::string& w) const;
    bool line_is_word(int r1, int c1, int r2, int c2, int r3, int c3) const;
    bool any_word_on_board() const;

public:
    WordBoard(const std::string& dictionary_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    size_t dictionary_size() const { return dictionary.size(); }
};
