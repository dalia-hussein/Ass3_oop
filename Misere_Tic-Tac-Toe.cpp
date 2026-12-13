#include"Misere_Tic-Tac-Toe.h"
#include <algorithm>
#include <utility>
MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}
bool MisereBoard :: update_board(const bgf :: Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x,y)){
        return false;
    }
    if(get_cell(x,y) != ' '){
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    return true;
}
bool MisereBoard :: is_lose(const bgf :: Player<char>& player) const{
    char symbol = player.get_symbol();
    for(int i =0; i<3; i++){
        if(board[i][0]==symbol && board[i][1]==symbol && board[i][2]==symbol){
            return true;
        }
    }
    for(int j=0; j<3; j++){
        if(board[0][j]==symbol && board[1][j]==symbol && board[2][j]==symbol){
            return true;
        }
    }
    if(board[0][0]==symbol && board[1][1]==symbol && board[2][2]==symbol){
        return true;
    }
    if(board[0][2]==symbol && board[1][1]==symbol && board[2][0]==symbol){
        return true;
    }
    return false;
}
bool MisereBoard :: is_win(const bgf :: Player<char>& player) const{
    return false;
}
bool MisereBoard :: is_draw(const bgf :: Player<char>& player) const{
    if(n_moves == 9){
        return true;
    }
    return false;
}
std::vector<bgf :: Move<char>> MisereBoard :: get_valid_moves(char symbol) const{
    std::vector<bgf :: Move<char>> moves;
    for(int i=0; i<rows; i++){
        for(int j=0; j<columns; j++){
            if(board[i][j]==' '){
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}
std::unique_ptr<bgf :: Board<char>> MisereBoard :: clone() const{
    auto copy = std::make_unique<MisereBoard>();
    copy->board = this->board;
    copy->n_moves = this->n_moves;
    return copy;
}
MisereUI::MisereUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        for (int i = 0; i < 2; i++) {
            std::string label = std::string("Player ") + symbols[i];
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);
            if (type == bgf::PlayerType::HUMAN){
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
            }
            else if (type == bgf::PlayerType::RANDOM){
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
            else if (type == bgf::PlayerType::AI){
                players[i] = std::make_shared<MisereAI>(name, symbols[i]);
            }
        }
        return players;
    }
    std::optional<bgf::Move<char>> MisereUI::get_human_move(const bgf::Player<char>& player) {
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
MisereAI::MisereAI(std::string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}
int MisereAI::minimax(
    std::unique_ptr<bgf::Board<char>> board,
    char currentSymbol,
    char aiSymbol,
    char opponentSymbol,
    int depth
) const {
    std::vector<bgf::Move<char>> moves =
        board->get_valid_moves(currentSymbol);
    if (moves.empty()) {
        return 0;
    }
    bool maximizing = (currentSymbol == aiSymbol);
    int bestScore = maximizing
        ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        auto nextBoard = board->clone();
        if (!nextBoard || !nextBoard->update_board(move)) {
            continue;
        }
        bgf::Player<char> currentPlayer(
            "Current Player",
            currentSymbol,
            bgf::PlayerType::AI
        );
        int score;
        if (nextBoard->is_lose(currentPlayer)) {
            if (currentSymbol == aiSymbol)
                score = -10 + depth;
            else
                score = 10 - depth;
        }
        else if (nextBoard->is_draw(currentPlayer)) {
            score = 0;
        }
        else {
            char nextSymbol =
                (currentSymbol == aiSymbol)
                ? opponentSymbol
                : aiSymbol;
            score = minimax(
                std::move(nextBoard),
                nextSymbol,
                aiSymbol,
                opponentSymbol,
                depth + 1
            );
        }
        if (maximizing) {
            bestScore = std::max(bestScore, score);
        }
        else {
            bestScore = std::min(bestScore, score);
        }
    }
    return bestScore;
}
std::optional<bgf::Move<char>> MisereAI::choose_move() {
    const bgf::Board<char>* originalBoard = this->get_board_ptr();
    if (!originalBoard)
        return std::nullopt;
    std::vector<bgf::Move<char>> moves =
        originalBoard->get_valid_moves(this->symbol);
    if (moves.empty())
        return std::nullopt;
    char aiSymbol = this->symbol;
    char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';
    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove = std::nullopt;
    for (const auto& move : moves) {
        auto nextBoard = originalBoard->clone();
        if (!nextBoard || !nextBoard->update_board(move)) {
            continue;
        }
        bgf::Player<char> aiPlayer(
            "AI",
            aiSymbol,
            bgf::PlayerType::AI
        );
        int score;
        if (nextBoard->is_lose(aiPlayer)) {
            score = -10;
        }
        else if (nextBoard->is_draw(aiPlayer)) {
            score = 0;
        }
        else {
            score = minimax(
                std::move(nextBoard),
                opponentSymbol,
                aiSymbol,
                opponentSymbol,
                1
            );
        }
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}
