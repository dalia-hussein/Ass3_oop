#include "FourInARowBoard.h"

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInARowBoard::get_drop_row(int column) const {
    if (column < 0 || column >= columns) return -1;

    for (int r = rows - 1; r >= 0; --r) {   
        if (board[r][column] == BLANK) return r;
    }
    return -1;   
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (x != get_drop_row(y)) return false;  

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FourInARowBoard::has_four(char symbol) const {
    const int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;

            for (const auto& d : directions) {
                int count = 1;
                int nr = r + d[0];
                int nc = c + d[1];
                while (in_bounds(nr, nc) && board[nr][nc] == symbol && count < WIN_LENGTH) {
                    ++count;
                    nr += d[0];
                    nc += d[1];
                }
                if (count == WIN_LENGTH) return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        int r = get_drop_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, symbol); 
        }
    }
    return moves;
}
