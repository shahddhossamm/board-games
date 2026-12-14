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
bool FourxFourXO::update_board(const bgf::Move<char>& move){}
