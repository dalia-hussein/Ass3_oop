#pragma once
#include"BoardGame_Framework.h"
#include <iostream>
#include <optional>
#include <array>
#include <limits>
#include <memory>
class NumericalUI : public bgf::ConsoleUI<char> {
public:
    NumericalUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};