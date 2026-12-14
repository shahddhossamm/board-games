#include "Pyramid Tic-Tac-Toe.h"
#include <iostream>
#include <vector>
#include <array>

using namespace std;

PyramidXO::PyramidXO(): bgf::Board<char>(3, 5, ' ')
{
    board[0][0] = '#'; // poasition won't be used
    board[0][1] = '#';
    board[0][3] = '#';
    board[0][4] = '#';
    board[1][0] = '#';
    board[1][4] = '#';
}
bool PyramidXO::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] == '#' || board[x][y] != ' ')
        return false;

    board[x][y] = symbol;
    ++n_moves;

    return true;
}

bool PyramidXO::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    if (board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol)
        return true;

    if (board[2][0] == symbol && board[2][1] == symbol && board[2][2] == symbol)
        return true;

    if (board[2][1] == symbol && board[2][2] == symbol && board[2][3] == symbol)
        return true;

    if (board[2][2] == symbol && board[2][3] == symbol && board[2][4] == symbol)
        return true;

    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    if (board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol)
        return true;

    return false;
}

bool PyramidXO::is_draw(const bgf::Player<char>& player) const
{
    return (n_moves == 9 && !is_win(player));
}

vector<bgf::Move<char>> PyramidXO::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == ' ')
            {
                valid_moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return valid_moves;
}

PyramidUI::PyramidUI():bgf::ConsoleUI<char>(3)
{}

array<shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players()
{
    auto create_player = [this](const string& label, char symbol)
    {
        string name = prompt_player_name(label);
        auto type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter x and y: ";

    while (!(cin >> x >> y) || !((x == 0 && y == 2) || (x == 1 && y >= 1 && y <= 3) || (x == 2 && y >= 0 && y <= 4)))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Enter valid pyramid coordinates: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}