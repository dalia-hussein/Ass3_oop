#pragma once
#include"BoardGame_Framework.h"
#include <iostream>
#include <optional>
#include <array>
#include <limits>
#include <memory>
class MisereBoard : public bgf :: Board<char>{
public:
    MisereBoard();
    bool update_board(const bgf :: Move<char>& move) override;
    bool is_win(const bgf :: Player<char>& player) const override;
    bool is_lose(const bgf :: Player<char>& player) const override;
    bool is_draw(const bgf :: Player<char>& player) const override;
    std::vector<bgf :: Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf :: Board<char>> clone() const override;
};
class MisereUI : public bgf::ConsoleUI<char> {
public:
    MisereUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
class MisereAI : public bgf::Player<char> {
private:
    int minimax(std::unique_ptr<bgf::Board<char>> board, char currentSymbol, char aiSymbol, char opponentSymbol, int depth) const;
public:
    MisereAI(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};