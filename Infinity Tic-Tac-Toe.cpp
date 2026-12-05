#include"Infinity Tic-Tic-Toe.h"
using namespace std;

InfinityXOBoard::InfinityXOBoard() : bgf::Board<char>(3, 3)
{}
bool InfinityXOBoard::is_win_for_symbol(char symbol)const
{
    for (int i = 0 ;i < 3 ; i++)
    {
        if(board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
        {
            return true;
        }
    }
    for (int j = 0 ; j < 3 ;j++)
    {
        if(board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol)
        {
            return true;
        }
    }
    if(board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol )
    {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol )
    {
        return true;
    }
    return false;
}
bool InfinityXOBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != BLANK )
    {
        return false;
    }
    board[x][y] = symbol;
    moveHistory.push_back(move);
    if(is_win_for_symbol(symbol))
    {
        return true;
    }
    if(moveHistory.size() > 6 )
    {
        bgf::Move<char> oldestMove = moveHistory.front() ;
        int oldX = oldestMove.get_x();
        int oldY = oldestMove.get_y();
        board[oldX][oldY] == BLANK;
        moveHistory.erase(moveHistory.begin());
    }
    return true ;
}
bool InfinityXOBoard::is_win(const bgf::Player<char>& player) const
{
    return is_win_for_symbol(player.get_symbol());
}
bool InfinityXOBoard::is_draw(const bgf::Player<char>& player)const 
{
    return false;
}
vector <bgf::Move<char>> InfinityXOBoard::get_valid_moves(char symbol)const
{
    vector<bgf::Move<char>>validMoves;
    for (int i = 0 ; i < 3 ; i++)
    {
        for (int j = 0 ; j < 3 ; j++)
        {
            if(board[i][j] == BLANK)
            {
                validMoves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return validMoves;
}
