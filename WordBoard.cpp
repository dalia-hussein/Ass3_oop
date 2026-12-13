#include "WordBoard.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

WordBoard::WordBoard(const std::string& dictionary_file)
    : bgf::Board<char>(3, 3, ' ') {
    std::ifstream file(dictionary_file);
    if (!file) {
        std::cout << "Warning: could not open " << dictionary_file << "\n";
        return;
    }
    std::string word;
    while (file >> word) {                        
        if (word.size() != 3) continue;            
        bool letters_only = std::all_of(word.begin(), word.end(),
                                        [](unsigned char ch) { return std::isalpha(ch); });
        if (!letters_only) continue;
        for (char& ch : word) ch = std::toupper(static_cast<unsigned char>(ch));
        dictionary.insert(word);
    }
}
bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != ' ') return false;
    if (!std::isalpha(static_cast<unsigned char>(letter))) return false;   
    if (n_moves >= MAX_MOVES) return false;

    board[x][y] = std::toupper(static_cast<unsigned char>(letter));        
    n_moves++;
    return true;
}
bool WordBoard::is_word(const std::string& w) const {
    return dictionary.count(w) > 0;
}

bool WordBoard::line_is_word(int r1, int c1, int r2, int c2, int r3, int c3) const {
    char a = board[r1][c1], b = board[r2][c2], c = board[r3][c3];
    if (a == ' ' || b == ' ' || c == ' ') return false;      
    std::string w;
    w += a; w += b; w += c;
    if (is_word(w)) return true;
    if (CHECK_REVERSE) {
        std::reverse(w.begin(), w.end());
        return is_word(w);
    }
    return false;
}
bool WordBoard::any_word_on_board() const {
    for (int i = 0; i < 3; i++) {
        if (line_is_word(i, 0, i, 1, i, 2)) return true;      
        if (line_is_word(0, i, 1, i, 2, i)) return true;      
    }
    if (line_is_word(0, 0, 1, 1, 2, 2)) return true;         
    if (line_is_word(0, 2, 1, 1, 2, 0)) return true;        
    return false;
}
bool WordBoard::is_win(const bgf::Player<char>&) const {
    return any_word_on_board();}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves >= MAX_MOVES && !any_word_on_board();}
    
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            if (board[i][j] == ' ')
                for (char letter = 'A'; letter <= 'Z'; letter++)
                    moves.emplace_back(i, j, letter);
    return moves;
}
