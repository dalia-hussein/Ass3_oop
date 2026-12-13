#include "PyramidUI.h"
#include <limits>
PyramidUI::PyramidUI() : bgf::ConsoleUI<char>() {}
void PyramidUI::display_board_matrix(const std::vector<std::vector<char>> &matrix) const
{
    system("cls");

    for (int row = 0; row < 3; row++)
    {
        int start = (row == 0) ? 2 : (row == 1) ? 1
                                                : 0;
        int end = (row == 0) ? 2 : (row == 1) ? 3
                                              : 4;

        for (int space = 0; space < 2 - row; space++)
            std::cout << "    ";

        for (int col = start; col <= end; col++)
            std::cout << "+---";
        std::cout << "+\n";

        for (int space = 0; space < 2 - row; space++)
            std::cout << "    ";

        for (int col = start; col <= end; col++)
            std::cout << "| " << matrix[row][col] << " ";
        std::cout << "|\n";
    }

    std::cout << "+---+---+---+---+---+\n";
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players()
{
    std::string name1 = this->prompt_player_name("Player 1");
    bgf::PlayerType type1 = this->prompt_player_type("Player 1");
    std::string name2 = this->prompt_player_name("Player 2");
    bgf::PlayerType type2 = this->prompt_player_type("Player 2");
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    if (type1 == bgf::PlayerType::RANDOM || type1 == bgf::PlayerType::AI)
    {
        players[0] = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    else
    {
        players[0] = std::make_shared<bgf::Player<char>>(name1, 'X', type1);
    }

    if (type2 == bgf::PlayerType::RANDOM || type2 == bgf::PlayerType::AI)
    {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else
    {
        players[1] = std::make_shared<bgf::Player<char>>(name2, 'O', type2);
    }
    return players;
}
std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char> &player)
{
    int row, col;
    std::cout << "player name: " << player.get_name() << std::endl;
    std::cout << "your symbol: " << player.get_symbol() << std::endl;
    std::cout << "Enter the row and column: \n";
    std::cin >> row >> col;
    if (!std::cin)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}