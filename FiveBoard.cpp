#include "FiveBoard.h"

bool FiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != ' ') return false;
    if (game_finished()) return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

int FiveBoard::count_sequences(char symbol) const {
    const int dr[4] = { 0, 1, 1,  1 };
    const int dc[4] = { 1, 0, 1, -1 };
    int count = 0;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            for (int d = 0; d < 4; d++) {
                int r2 = r + 2 * dr[d];            
                int c2 = c + 2 * dc[d];
                if (!in_bounds(r2, c2)) continue;
                if (board[r][c] == symbol &&
                    board[r + dr[d]][c + dc[d]] == symbol &&
                    board[r2][c2] == symbol) {
                    count++;
                }
            }
        }
    }
    return count;
}

static char other_symbol(char s) { return (s == 'X') ? 'O' : 'X'; }

bool FiveBoard::is_win(const bgf::Player<char>& player) const {
    if (!game_finished()) return false;
    char me = player.get_symbol();
    return count_sequences(me) > count_sequences(other_symbol(me));
}

bool FiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (!game_finished()) return false;
    char me = player.get_symbol();
    return count_sequences(me) < count_sequences(other_symbol(me));
}

bool FiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (!game_finished()) return false;
    char me = player.get_symbol();
    return count_sequences(me) == count_sequences(other_symbol(me));
}

std::vector<bgf::Move<char>> FiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
    return moves;
}
