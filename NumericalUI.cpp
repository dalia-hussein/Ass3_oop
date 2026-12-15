#include"NumericalUI.h"
NumericalUI::NumericalUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> NumericalUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        const char symbols[2] = { 'O', 'E' };
        for (int i = 0; i < 2; i++) {
            std::string label = std::string("Player ") + symbols[i];
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);
            if (type == bgf::PlayerType::HUMAN)
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
            else {
                if (type == bgf::PlayerType::AI)
                    display_message("Smart AI is not available in Numerical, using Random for " + name + ".");
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
        }
        return players;
    }
    std::optional<bgf::Move<char>> NumericalUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0 to 2): ";
        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2 ) {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a valid Numerical position (0 to 2): ";
        }
        int number;
        bool valid = false;
        while(!valid){
            std::cout<<"Enter your number(1 to 9): ";
            if(!(std::cin>>number)){
                if (std::cin.eof()) return std::nullopt;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout<<"Invalid input. Enter a number.\n";
                continue;
            }
            if(number < 1 || number > 9){
                std::cout<<"Invaled number. Try again.\n";
            }
            else if(player.get_symbol() == 'O' && number % 2 == 0){
                std::cout<<"Invaled number. Try again.\n";
            }
            else if(player.get_symbol() == 'E' && number % 2 != 0){
                std::cout<<"Invaled number. Try again.\n";
            }
            else{
                valid = true;
            }
        }
        char digit = static_cast<char>('0' + number);
        return bgf::Move<char>(x, y, digit);
    }