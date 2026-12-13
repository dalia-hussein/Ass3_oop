#include "WordUI.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <string>

WordUI::WordUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char ids[2] = { '1', '2' };      

    for (int i = 0; i < 2; i++) {
        std::string label = std::string("Player ") + ids[i];
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, ids[i], type);
        } else {
            if (type == bgf::PlayerType::AI)
                display_message("Smart AI is not available here, using Random for " + name + ".");
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, ids[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> WordUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
              << ", enter row, column and a letter (e.g. 1 2 A): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2
           || !std::isalpha(static_cast<unsigned char>(letter))) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Row/column 0-2 then one letter: ";
    }
    return bgf::Move<char>(x, y, letter);
}
