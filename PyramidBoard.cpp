#include "PyramidBoard.h"
Pyramid::Pyramid() : bgf::Board<char>(3, 5, ' ') {}
bool Pyramid::update_board(const bgf::Move<char> &move)
{
    int row = move.get_x();
    int col = move.get_y();
    if (row < 0 || row >= 3 || col < 0 || col >= 5)
    {
        return false;
    }
    if (row == 0 && col != 2 || row == 1 && (col < 1 || col > 3))
        return false;
    if (board[row][col] != ' ')
        return false;
    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}
bool Pyramid::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();
    // Horizontal
    if (board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol)
    {
        return true;
    }
    if (board[2][0] == symbol && board[2][1] == symbol && board[2][2] == symbol)
        return true;
    if (board[2][1] == symbol && board[2][2] == symbol && board[2][3] == symbol)
        return true;
    if (board[2][2] == symbol && board[2][3] == symbol && board[2][4] == symbol)
        return true;
    // vertical
    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol)
        return true;
    // diagonal
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;
    if (board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol)
        return true;
    return false;
}
std::vector<bgf::Move<char>> Pyramid::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 5; col++)
            if ((row == 0 && col == 2) || (row == 1 && col >= 1 && col <= 3) || row == 2)
            {
                if (board[row][col] == ' ')
                {
                    moves.push_back(bgf::Move<char>(row, col, symbol));
                }
            }
    }
    return moves;
}
bool Pyramid::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9;
}