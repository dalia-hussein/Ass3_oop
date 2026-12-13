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
      

void play_infinity() {
    auto board = std::make_shared<InfinityBoard>();
    auto ui = std::make_shared<InfinityUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();}

void play_memory() {
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();}

void play_five() {
    auto board = std::make_shared<FiveBoard>();
    auto ui = std::make_shared<FiveUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();}

void play_word() {
    auto board = std::make_shared<WordBoard>();
    auto ui = std::make_shared<WordUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main() {
    while (true) {
        std::cout << "\n===== Board Games =====\n"
                  << "1. Memory Tic-Tac-Toe\n"
                  << "2. Infinity Tic-Tac-Toe\n"
                  << "3. Five Tic-Tac-Toe\n"
                  << "4. Word Tic-Tac-Toe\n"
                  << "0. Exit\n> ";
        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }
        if (choice == 0) break;
        else if (choice == 1) play_memory();
        else if (choice == 2) play_infinity();
        else if (choice == 3) play_five();
        else if (choice == 4) play_word();
        else std::cout << "Invalid choice.\n";
    }
    std::cout << "Goodbye!\n";
    return 0;
}
