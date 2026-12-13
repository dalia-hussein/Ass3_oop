#include "FourbyFourBoard.h"
// Initializes the 4*4 board and sets the starting positions of the tokens.
FourbyFour::FourbyFour() : bgf::Board<char>(4, 4, ' ')
{
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}
// Validates the move and moves the token to the new position.
bool FourbyFour::update_board(const bgf::Move<char> &move)
{
    if (!move.has_origin())
    {
        return false;
    }
    int fromrow = move.get_from_x().value();
    int fromcol = move.get_from_y().value();
    int torow = move.get_x();
    int tocol = move.get_y();
    if (fromrow < 0 || fromrow >= 4 || fromcol < 0 || fromcol >= 4 || torow < 0 || torow >= 4 || tocol < 0 || tocol >= 4)
    {
        return false;
    }
    char symbol = move.get_symbol();
    if (board[fromrow][fromcol] != symbol)
    {
        return false;
    }
    if (board[torow][tocol] != ' ')
    {
        return false;
    }
    bool horizontal = (fromrow == torow && (tocol == fromcol + 1 || tocol == fromcol - 1));
    bool vertical = (fromcol == tocol && (torow == fromrow + 1 || torow == fromrow - 1));
    if (!horizontal && !vertical)
    {
        return false;
    }
    board[fromrow][fromcol] = ' ';
    board[torow][tocol] = symbol;
    return true;
}
// check if the player has three consecutive symbols in a row,column,diagonal.
bool FourbyFour::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 2; col++)
        {
            if (board[row][col] == symbol && board[row][col + 1] == symbol && board[row][col + 2] == symbol)
            {
                return true;
            }
        }
    }
    for (int col = 0; col < 4; col++)
    {
        for (int row = 0; row < 2; row++)
        {
            if (board[row][col] == symbol && board[row + 1][col] == symbol && board[row + 2][col] == symbol)
            {
                return true;
            }
        }
    }
    for (int row = 0; row < 2; row++)
    {
        for (int col = 0; col < 2; col++)
        {
            if (board[row][col] == symbol && board[row + 1][col + 1] == symbol && board[row + 2][col + 2] == symbol)
            {
                return true;
            }
        }
    }
    for (int row = 2; row < 4; row++)
    {
        for (int col = 0; col < 2; col++)
        {
            if (board[row][col] == symbol && board[row - 1][col + 1] == symbol && board[row - 2][col + 2] == symbol)
            {
                return true;
            }
        }
    }
    return false;
}
// return all valid moves available for the given player.
std::vector<bgf::Move<char>> FourbyFour::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (board[row][col] == symbol)
            {
                if (row - 1 >= 0 && board[row - 1][col] == ' ')
                {
                    moves.push_back(bgf::Move<char>(row - 1, col, symbol, row, col));
                }
                if (row + 1 < 4 && board[row + 1][col] == ' ')
                {
                    moves.push_back(bgf::Move<char>(row + 1, col, symbol, row, col));
                }
                if (col - 1 >= 0 && board[row][col - 1] == ' ')
                {
                    moves.push_back(bgf::Move<char>(row, col - 1, symbol, row, col));
                }
                if (col + 1 < 4 && board[row][col + 1] == ' ')
                {
                    moves.push_back(bgf::Move<char>(row, col + 1, symbol, row, col));
                }
            }
        }
    }
    return moves;
}
// check if the opponent player has no valid moves available.
bool FourbyFour::is_draw(const bgf::Player<char> &player) const
{
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    std::vector<bgf::Move<char>> moves;
    moves = get_valid_moves(opponent);
    return moves.empty();
}
