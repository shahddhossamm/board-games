#include "Pyramid Tic-Tac-Toe.h"
#include <iostream>
#include <vector>
#include <optional>
#include <array>
#include <limits>
#include <algorithm>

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
    auto create_player = [this](const string& label, char symbol)-> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        auto type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return make_shared<PyramidAIPlayer>(name, symbol);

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

bool PyramidXO::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = ' ';
    --n_moves;

    return true;
}

unique_ptr<bgf::Board<char>> PyramidXO::clone() const
{
    return make_unique<PyramidXO>(*this);
}

char PyramidAIPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}

PyramidAIPlayer::PyramidAIPlayer(string name, char symbol):bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{}

int PyramidAIPlayer::minimax(bgf::Board<char>& sim_board,int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(name, symbol, bgf::PlayerType::AI);

    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
    if (sim_board.is_win(self_probe))
        return 10 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 10;

    if (sim_board.is_draw(self_probe))
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(symbol))
        {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            best_score = std::max(best_score, score);
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(move);
            best_score = std::min(best_score, score);
        }
        return best_score;
    }
}

optional<bgf::Move<char>> PyramidAIPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
        return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();

    if (!sim_board)
        return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);

    if (candidates.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
