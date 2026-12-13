#include "FourbyFourAI.h"
#include <algorithm>
#include <limits>

FourbyFourAI::FourbyFourAI(const std::string &name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

// Evaluates how good the current board is for the AI.
int FourbyFourAI::evaluate(const bgf::Board<char> &board) const
{
    char aiSymbol = get_symbol();
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';

    // Temporary players, only used to ask the board who has won.
    bgf::Player<char> ai("AI", aiSymbol, bgf::PlayerType::AI);
    bgf::Player<char> enemy("Opponent", opponent, bgf::PlayerType::AI);

    if (board.is_win(ai))
        return 10000;
    if (board.is_win(enemy))
        return -10000;

    const auto &grid = board.get_board_matrix();

    // The 4 directions: right, down, down-right, down-left.
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    int score = 0;
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            for (const auto &d : directions)
            {
                // Skip lines of 3 that would leave the board.
                if (!board.in_bounds(row + 2 * d[0], col + 2 * d[1]))
                    continue;

                int aiCount = 0, opponentCount = 0;
                for (int i = 0; i < 3; i++)
                {
                    char cell = grid[row + i * d[0]][col + i * d[1]];
                    if (cell == aiSymbol)
                        aiCount++;
                    else if (cell == opponent)
                        opponentCount++;
                }

                // A line is useful only if the other side is not in it.
                if (opponentCount == 0)
                    score += aiCount * aiCount;
                if (aiCount == 0)
                    score -= opponentCount * opponentCount;
            }
        }
    }
    return score;
}

// Looks ahead: the AI picks the highest score, the opponent the lowest.
int FourbyFourAI::minimax(const bgf::Board<char> &board, char currentSymbol,
                          int depth, bool maximizing) const
{
    int score = evaluate(board);

    if (score == 10000)
        return score + depth; // a faster win is better
    if (score == -10000)
        return score - depth; // a later loss is better
    if (depth == 0)
        return score;

    std::vector<bgf::Move<char>> moves = board.get_valid_moves(currentSymbol);
    if (moves.empty())
        return 0; // draw

    char next = (currentSymbol == 'X') ? 'O' : 'X';
    int bestScore = maximizing ? std::numeric_limits<int>::min()
                               : std::numeric_limits<int>::max();

    for (const auto &move : moves)
    {
        auto newBoard = board.clone(); // try the move on a copy
        newBoard->update_board(move);

        int result = minimax(*newBoard, next, depth - 1, !maximizing);

        bestScore = maximizing ? std::max(bestScore, result)
                               : std::min(bestScore, result);
    }
    return bestScore;
}

// Tries every possible move and returns the one with the best score.
std::optional<bgf::Move<char>> FourbyFourAI::choose_move()
{
    if (!boardPtr)
        return std::nullopt;

    char aiSymbol = get_symbol();
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';

    int bestScore = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> bestMove;

    for (const auto &move : boardPtr->get_valid_moves(aiSymbol))
    {
        auto newBoard = boardPtr->clone();
        newBoard->update_board(move);

        int score = minimax(*newBoard, opponent, 3, false);
        if (score > bestScore)
        {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}
