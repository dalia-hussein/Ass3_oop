#include "FourInARowUI.h"
#include <iostream>
#include <limits>
#include <string>

FourInARowUI::FourInARowUI(std::shared_ptr<const FourInARowBoard> board)
    : bgf::ConsoleUI<char>(3), board(std::move(board)) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    display_message("Four-in-a-row: choose a column (0 to 6), your mark falls to the lowest empty row.");
    display_message("The first player to get four marks in a row (horizontal, vertical or diagonal) wins.");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        }
        else {
            if (type == bgf::PlayerType::AI)
                display_message("Smart AI is not available in Four-in-a-row, using Random for " + name + ".");
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int column;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), choose a column (0 to 6): ";

    while (true) {
        if (!(std::cin >> column) || column < 0 || column > 6) {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 0 and 6: ";
            continue;
        }

        int row = board->get_drop_row(column);   
        if (row == -1) {
            std::cout << "Column " << column << " is full. Choose another column: ";
            continue;
        }
        return bgf::Move<char>(row, column, player.get_symbol());
    }
}
