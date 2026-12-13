#pragma once
#include <array>
#include <memory>
#include <optional>
#include "BoardGame_Framework.h"

class FiveUI : public bgf::ConsoleUI<char> {
public:
    FiveUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
