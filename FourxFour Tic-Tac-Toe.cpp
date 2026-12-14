#include "FourxFour Tic-Tac-Toe.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <utility>
using namespace std;

// ==================== FourxFourXO===========

FourxFourXO::FourxFourXO(): bgf::Board<char>(4, 4, ' ')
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
bool FourxFourXO::update_board(const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    int to_x = move.get_x();
    int to_y = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
        return false;

    if (board[from_x][from_y] != symbol)
        return false;

    if (board[to_x][to_y] != ' ')
        return false;

    if (!((from_x == to_x && abs(from_y - to_y) == 1) || (from_y == to_y ) && abs(from_x - to_x) == 1)))
        return false;

    board[from_x][from_y] = ' ';
    board[to_x][to_y] = symbol;

    ++n_moves;

    return true;
}
