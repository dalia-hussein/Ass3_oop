#include "SUSUI.h"
#include <iostream>
#include <limits>
#include <string>

SUSUI::SUSUI(std::shared_ptr<const SUSBoard> board)
    : bgf::ConsoleUI<char>(3), board(std::move(board)) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players() {
    display_message("SUS Game: Player 1 always places 'S' and Player 2 always places 'U'.");
    display_message("Every S-U-S line you complete gives you one point. Most points wins.");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'S', 'U' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        }
        else {
            if (type == bgf::PlayerType::AI)
                display_message("Smart AI is not available in SUS, using Random for " + name + ".");
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> SUSUI::get_human_move(const bgf::Player<char>& player) {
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

void SUSUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);   
    if (board) {
        std::cout << "Score -> S: " << board->get_score_s()
            << " | U: " << board->get_score_u() << "\n";
    }
}
