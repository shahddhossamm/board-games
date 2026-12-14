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
bool FourxFourXO::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();
        
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol)
            {
                return true;
            }
        }
    }
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 2; i++)
        {
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
            {
                return true;
            }
        }
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;

    if (board[1][1] == symbol && board[2][2] == symbol && board[3][3] == symbol)
        return true;

    if (board[0][1] == symbol && board[1][2] == symbol && board[2][3] == symbol)
        return true;

    if (board[1][0] == symbol && board[2][1] == symbol && board[3][2] == symbol)
        return true;
    return false;
}

bool FourxFourXO::is_draw(const bgf::Player<char>& player) const
{
    return false;
}

vector<bgf::Move<char>>
FourxFourXO::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == symbol)
            {
                // check Up
                if (in_bounds(i - 1, j) &&
                    board[i - 1][j] == ' ')
                {
                    valid_moves.push_back(
                        bgf::Move<char>(i - 1, j, symbol, i, j)
                    );
                }

                // check Down
                if (in_bounds(i + 1, j) &&
                    board[i + 1][j] == ' ')
                {
                    valid_moves.push_back(
                        bgf::Move<char>(i + 1, j, symbol, i, j)
                    );
                }

                //check  Left
                if (in_bounds(i, j - 1) &&
                    board[i][j - 1] == ' ')
                {
                    valid_moves.push_back(
                        bgf::Move<char>(i, j - 1, symbol, i, j)
                    );
                }

                //check Right
                if (in_bounds(i, j + 1) &&
                    board[i][j + 1] == ' ')
                {
                    valid_moves.push_back(
                        bgf::Move<char>(i, j + 1, symbol, i, j)
                    );
                }
            }
        }
    }

    return valid_moves;
}
