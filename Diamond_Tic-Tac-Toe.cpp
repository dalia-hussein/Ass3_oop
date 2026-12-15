#include"Diamond_Tic-Tac-Toe.h"
#include<cstdlib>
DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, ' ') {}
bool DiamondBoard::update_board(const bgf::Move<char> &move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x,y)){
        return false;
    }
    if (abs(x-2) + abs(y-2) > 2){
        return false;
    }
    if (board[x][y]!=' '){
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}
bool DiamondBoard::is_win(const bgf :: Player<char>& player) const{
    char symbol = player.get_symbol();
    bool horizontal3 = false;
    bool horizontal4 = false;
    bool vertical3 = false;
    bool vertical4 = false;
    bool diagonal3 = false;
    bool antidiagonal3 = false;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol) {
                horizontal3 = true;
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 1; j++) {
            if (board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol && board[i][j+3] == symbol) {
                horizontal4 = true;
            }
        } 
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[j][i] == symbol && board[j+1][i] == symbol && board[j+2][i] == symbol) {
                vertical3 = true;
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 1; j++) {
            if (board[j][i] == symbol && board[j+1][i] == symbol && board[j+2][i] == symbol && board[j+3][i] == symbol) {
                vertical4 = true;
            }
        } 
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol) {
                diagonal3 = true;
            }
        }
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 2; j < 5; j++) {
            if (board[i][j] == symbol && board[i+1][j-1] == symbol && board[i+2][j-2] == symbol) {
                antidiagonal3 = true;
            }
        }
    }
    if(horizontal4 && vertical3 || horizontal4 && diagonal3 || horizontal4 && antidiagonal3){
        return true;
    }
    else if(horizontal3 && vertical4){
        return true;
    }
    else if(vertical4 && diagonal3 || vertical4 && antidiagonal3){
        return true;
    }
    return false;
}
bool DiamondBoard::is_draw(const bgf :: Player<char>& player) const{
    if(n_moves==13){
        return true;
    }
    return false;
}
std::vector<bgf :: Move<char>> DiamondBoard::get_valid_moves(char symbol) const{
    std::vector<bgf :: Move<char>> moves;
    for(int i=0; i<rows; i++){
        for(int j=0; j<columns; j++){
            if(board[i][j]==' ' && abs(i-2) + abs(j-2) <= 2){
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}
DiamondUI :: DiamondUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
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
    std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0 to 4): ";
        while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4 || abs(x-2) + abs(y-2) > 2) {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a valid Diamond position (0 to 4): ";
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }
    void DiamondUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    int first[] = {2, 1, 0, 1, 2};
    int last[]  = {2, 3, 4, 3, 2};
    std::string header(26, ' ');
    for (int j = 0; j < 5; j++){
        header[8 + 4 * j] = '0' + j;
    }
    std::cout << header << "\n\n";
    auto printBorder = [](int start, int end) {
        std::cout << std::string(6 + 4 * start, ' ');
        for (int j = start; j <= end; j++){
            std::cout << "+---";
        }
        std::cout << "+\n";
    };
    for (int i = 0; i < 5; i++) {
        if (i == 0){
            printBorder(first[i], last[i]);
        }
        std::cout << "  " << i << "   " << std::string(4 * first[i], ' ');
        for (int j = first[i]; j <= last[i]; j++){
            std::cout << "| " << matrix[i][j] << " ";
        }
        std::cout << "|\n";
        if (i < 4) {
            int start = (first[i] < first[i + 1]) ? first[i] : first[i + 1];
            int end = (last[i] > last[i + 1]) ? last[i] : last[i + 1];
            printBorder(start, end);
        }
        else {
            printBorder(first[i], last[i]);
        }
    }
}