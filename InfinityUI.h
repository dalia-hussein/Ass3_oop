#pragma once
#include "BoardGame_Framework.h"

class InfinityUI : public bgf::ConsoleUI<char> {
public:
    InfinityUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        for (int i = 0; i < 2; i++) {
            std::string label = std::string("Player ") + symbols[i];
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);
            if (type == bgf::PlayerType::HUMAN)
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
            else {
                if (type == bgf::PlayerType::AI)
                    display_message("Smart AI is not available in Infinity, using Random for " + name + ".");
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
        }
        return players;
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int x, y;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0 to 2): ";
        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }
};
