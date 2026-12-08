#include "MemoryBoard.h"
#include <vector>
MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}
bool MemoryBoard::update_board(const bgf::Move<char> &move)
{
    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();
    if (row < 0 || row >= rows)
    {
        return false;
    }
    if (column < 0 || column >= columns)
    {
        return false;
    }
    if (board[row][column] != ' ')
    {
        return false;
    }
    board[row][column] = symbol;
    n_moves++;
    return true;
}
bool MemoryBoard::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
        {
            return true;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
        {
            return true;
        }
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
    {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
    {
        return true;
    }
    return false;
}
bool MemoryBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves == rows * columns && !is_win(player))
    {
        return true;
    }
    return false;
}

std::vector<bgf :: Move<char>> MemoryBoard::get_valid_moves(char symbol) const{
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

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const{
    std::vector<std::vector<char>> display = board;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            if (board[i][j] != ' ')
                display[i][j] = '?';
    return display;
}
