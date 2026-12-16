#include <iostream>
#include <limits>
#include <memory>
#include "BoardGame_Framework.h"
#include "InfinityBoard.h"
#include "InfinityUI.h"
#include "MemoryBoard.h"
#include "MemoryUI.h"
#include "FiveBoard.h"
#include "FiveUI.h"
#include "WordBoard.h"
#include "WordUI.h"
#include "SUSBoard.h"
#include "SUSUI.h"
#include "FourInARowBoard.h"
#include "FourInARowUI.h"
#include "FourbyFourBoard.h"
#include "FourbyFourUI.h"
#include "PyramidBoard.h"
#include "PyramidUI.h"
#include "Diamond_Tic-Tac-Toe.h"
#include "Misere_Tic-Tac-Toe.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"
void play_four_in_a_row()
{
    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowUI>(board);
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_sus()
{
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSUI>(board);
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_infinity()
{
    auto board = std::make_shared<InfinityBoard>();
    auto ui = std::make_shared<InfinityUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_memory()
{
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_five()
{
    auto board = std::make_shared<FiveBoard>();
    auto ui = std::make_shared<FiveUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_word()
{
    auto board = std::make_shared<WordBoard>();
    auto ui = std::make_shared<WordUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_fourbyfour()
{
    auto board = std::make_shared<FourbyFour>();
    auto ui = std::make_shared<FourbyFourUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_pyramid()
{
    auto board = std::make_shared<Pyramid>();
    auto ui = std::make_shared<PyramidUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_diamond_tic_tac_toe()
{
    auto board = std::make_shared<DiamondBoard>();
    auto ui = std::make_shared<DiamondUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_misere_tic_tac_toe()
{
    auto board = std::make_shared<MisereBoard>();
    auto ui = std::make_shared<MisereUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_numerical_tic_tac_toe()
{
    auto board = std::make_shared<Numerical>();
    auto ui = std::make_shared<NumericalUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n===== Board Games =====\n"
                  << "1. Memory Tic-Tac-Toe\n"
                  << "2. Infinity Tic-Tac-Toe\n"
                  << "3. Five Tic-Tac-Toe\n"
                  << "4. Word Tic-Tac-Toe\n"
                  << "5. SUS\n"
                  << "6. Four-in-a-row\n"
                  << "7. Four-by-Four\n"
                  << "8. Pyramid\n"
                  << "9. Diamond Tic-Tac-Toe\n"
                  << "10. Misere Tic-Tac-Toe\n"
                  << "11. Numerical Tic-Tac-Toe\n"
                  << "0. Exit\n> ";
        int choice;
        if (!(std::cin >> choice))
        {
            if (std::cin.eof())
                break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }
        if (choice == 0)
            break;
        else if (choice == 1)
            play_memory();
        else if (choice == 2)
            play_infinity();
        else if (choice == 3)
            play_five();
        else if (choice == 4)
            play_word();
        else if (choice == 5)
            play_sus();
        else if (choice == 6)
            play_four_in_a_row();
        else if (choice == 7)
            play_fourbyfour();
        else if (choice == 8)
            play_pyramid();
        else if (choice == 9)
            play_diamond_tic_tac_toe();
        else if (choice == 10)
            play_misere_tic_tac_toe();
        else if (choice == 11)
            play_numerical_tic_tac_toe();
        else
            std::cout << "Invalid choice.\n";
    }
    std::cout << "Goodbye!\n";
    return 0;
}
