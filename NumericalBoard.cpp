#include "NumericalBoard.h"
Numerical::Numerical() : bgf::Board<char>(3, 3, ' ') {}
bool Numerical::update_board(const bgf::Move<char> &move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol(); // the chosen number stored as a char
    if (!in_bounds(row, col))
        return false;
    if (board[row][col] != ' ')
        return false;
    if (symbol < '1' || symbol > '9')
        return false;
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            if (board[r][c] == symbol)
                return false;
        }
    }
    int num = symbol - '0'; // from char to int
    if ((num % 2 == 0 && n_moves % 2 == 0) || (num % 2 != 0 && n_moves % 2 != 0))
        return false;
    board[row][col] = symbol;
    n_moves++;
    return true;
}
bool Numerical::is_win(const bgf::Player<char> &player) const
{
    for (int r = 0; r < 3; r++)
    {
        int sum = 0;
        bool complete = true;
        for (int c = 0; c < 3; c++)
        {
            if (board[r][c] == ' ')
                complete = false; // the row is not complete
            else
            {
                sum = sum + int(board[r][c] - '0');
            }
        }
        if (complete == true && sum == 15)
            return true;
    }
    for (int c = 0; c < 3; c++)
    {
        int sum = 0;
        bool complete = true;
        for (int r = 0; r < 3; r++)
        {
            if (board[r][c] == ' ')
                complete = false;
            else
            {
                sum = sum + int(board[r][c] - '0');
            }
        }
        if (complete == true && sum == 15)
            return true;
    }
    int sum = 0;
    bool complete = true;
    for (int i = 0; i < 3; i++)
    {
        if (board[i][i] == ' ')
            complete = false;
        else
        {
            sum = sum + int(board[i][i] - '0');
        }
    }
    if (complete == true && sum == 15)
        return true;
    sum = 0;
    complete = true;
    for (int i = 0; i < 3; i++)
    {
        if (board[i][2 - i] == ' ')
            complete = false;
        else
        {
            sum = sum + int(board[i][2 - i] - '0');
        }
    }
    if (complete == true && sum == 15)
        return true;
    return false;
}
std::vector<bgf::Move<char>> Numerical::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            if (board[r][c] == ' ')
            {
                for (int i = 1; i < 10; i++)
                {
                    if ((i % 2 == 0 && n_moves % 2 != 0) || (i % 2 != 0 && n_moves % 2 == 0))
                    {
                        bool used = false;
                        char digit = char(i + '0');
                        for (int x = 0; x < 3; x++)
                        {
                            for (int y = 0; y < 3; y++)
                            {
                                if (board[x][y] == digit)
                                    used = true;
                            }
                        }
                        if (!used)
                        {
                            moves.push_back(bgf::Move<char>(r, c, digit));
                        }
                    }
                }
            }
        }
    }
    return moves;
}
bool Numerical::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9;
}
