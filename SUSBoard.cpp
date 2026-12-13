#include "SUSBoard.h"

namespace {
    constexpr int LINES[8][3][2] = {
        { {0, 0}, {0, 1}, {0, 2} },
        { {1, 0}, {1, 1}, {1, 2} },
        { {2, 0}, {2, 1}, {2, 2} },
        { {0, 0}, {1, 0}, {2, 0} },
        { {0, 1}, {1, 1}, {2, 1} },
        { {0, 2}, {1, 2}, {2, 2} },
        { {0, 0}, {1, 1}, {2, 2} },
        { {0, 2}, {1, 1}, {2, 0} }
    };
}

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::board_full() const {
    return n_moves == rows * columns;
}

int SUSBoard::score_of(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

int SUSBoard::opponent_score_of(char symbol) const {
    return (symbol == 'S') ? score_u : score_s;
}

int SUSBoard::count_sus_through(int x, int y) const {
    int count = 0;
    for (const auto& line : LINES) {
        bool passes_through_cell = false;
        for (const auto& cell : line) {
            if (cell[0] == x && cell[1] == y) passes_through_cell = true;
        }
        if (!passes_through_cell) continue;

        if (board[line[0][0]][line[0][1]] == 'S' &&
            board[line[1][0]][line[1][1]] == 'U' &&
            board[line[2][0]][line[2][1]] == 'S') {
            ++count;
        }
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (sym != 'S' && sym != 'U') return false;
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = sym;
    ++n_moves;

    int gained = count_sus_through(x, y);
    if (sym == 'S') score_s += gained;
    else            score_u += gained;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    return board_full() && score_of(s) > opponent_score_of(s);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    return board_full() && score_of(s) < opponent_score_of(s);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    return board_full() && score_of(s) == opponent_score_of(s);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
