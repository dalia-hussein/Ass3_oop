#include "FourbyFourUI.h"
#include "FourbyFourAI.h"
#include <limits>
FourbyFourUI::FourbyFourUI() : bgf::ConsoleUI<char>() {}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourbyFourUI::setup_players()
{
    std::string name1 = this->prompt_player_name("Player 1");
    bgf::PlayerType type1 = this->prompt_player_type("Player 1");
    std::string name2 = this->prompt_player_name("Player 2");
    bgf::PlayerType type2 = this->prompt_player_type("Player 2");
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    if (type1 == bgf::PlayerType::RANDOM)
    {
        players[0] = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    else if (type1 == bgf::PlayerType::AI)
    {
        players[0] = std::make_shared<FourbyFourAI>(name1, 'X');
    }
    else
    {
        players[0] = std::make_shared<bgf::Player<char>>(name1, 'X', type1);
    }

    if (type2 == bgf::PlayerType::RANDOM)
    {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else if (type2 == bgf::PlayerType::AI)
    {
        players[1] = std::make_shared<FourbyFourAI>(name2, 'O');
    }
    else
    {
        players[1] = std::make_shared<bgf::Player<char>>(name2, 'O', type2);
    }
    return players;
}
std::optional<bgf::Move<char>> FourbyFourUI::get_human_move(const bgf::Player<char> &player)
{
    int from_row, from_col, to_row, to_col;
    std::cout << "Enter the row and column of the token: ";
    std::cin >> from_row >> from_col;
    if (!std::cin)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    std::cout << "Enter the destination row and column: ";
    std::cin >> to_row >> to_col;
    if (!std::cin)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(to_row, to_col, player.get_symbol(), from_row, from_col);
}