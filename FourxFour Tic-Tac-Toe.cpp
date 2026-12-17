#include "FourxFour Tic-Tac-Toe.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <utility>
#include <optional>
#include <array>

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
    if (board[0][3] == symbol && board[1][2] == symbol && board[2][1] == symbol)
        return true;

    if (board[1][2] == symbol && board[2][1] == symbol && board[3][0] == symbol)
        return true;

    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    if (board[1][3] == symbol && board[2][2] == symbol && board[3][1] == symbol)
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

bool FourxFourXO::undo_move(
    const bgf::Move<char>& move)
{
    if (!move.has_origin())
        return false;

    int from_x = move.get_from_x().value(); //as we already checked by origin that it has value so no worries
    int from_y = move.get_from_y().value();

    int to_x = move.get_x();
    int to_y = move.get_y();

    char symbol = move.get_symbol();

    board[to_x][to_y] = ' ';
    board[from_x][from_y] = symbol;

    --n_moves;

    return true;
}

unique_ptr<bgf::Board<char>>FourxFourXO::clone() const
{
    return make_unique<FourxFourXO>(*this);
}

// =================================AI player=====================≈============

FourxFourAIPlayer::FourxFourAIPlayer(string name, char symbol):bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI)
{}

char FourxFourAIPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}
int FourxFourAIPlayer::evaluate(const bgf::Board<char>& b) const
{
    int score = 0;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            for (int dx = -1; dx <= 1; dx++)
            {
                for (int dy = -1; dy <= 1; dy++)
                {
                    if (dx == 0 && dy == 0)
                        continue;

                    int end_x = i + 2 * dx;
                    int end_y = j + 2 * dy;

                    if (end_x < 0 || end_x >= 4 ||
                        end_y < 0 || end_y >= 4)
                        continue;

                    int mine = 0;
                    int opponent = 0;

                    for (int k = 0; k < 3; k++)
                    {
                        char cell = b.get_cell(
                            i + k * dx,
                            j + k * dy
                        );

                        if (cell == symbol)
                            mine++;
                        else if (cell == opponent_symbol())
                            opponent++;
                    }

                    if (opponent == 0)
                    {
                        if (mine == 1) score += 1;
                        if (mine == 2) score += 5;
                    }

                    if (mine == 0)
                    {
                        if (opponent == 1) score -= 1;
                        if (opponent == 2) score -= 5;
                    }
                }
            }
        }
    }

    return score;
}

int FourxFourAIPlayer::minimax(bgf::Board<char>& sim_board, int depth,bool is_maximizing) const
{
    bgf::Player<char> self(
        name, symbol, bgf::PlayerType::AI);

    bgf::Player<char> opponent(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(self))
        return 1000 - depth;

    if (sim_board.is_win(opponent))
        return depth - 1000;

    if (depth == 4)
        return evaluate(sim_board);

    char current_symbol =
        is_maximizing ? symbol : opponent_symbol();

    auto moves =
        sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate(sim_board);

    int best_score = is_maximizing
        ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();

    for (const auto& move : moves)
    {
        sim_board.update_board(move);

        int score = minimax(
            sim_board, depth + 1, !is_maximizing);

        sim_board.undo_move(move);

        if (is_maximizing)
            best_score = max(best_score, score);
        else
            best_score = min(best_score, score);
    }

    return best_score;
}


optional<bgf::Move<char>> FourxFourAIPlayer::choose_move()
{
    const bgf::Board<char>* current_board =
        get_board_ptr();

    if (!current_board)
        return nullopt;

    auto sim_board = current_board->clone();

    if (!sim_board)
        return nullopt;

    auto moves = sim_board->get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;

    int best_score =
        numeric_limits<int>::min();

    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        sim_board->update_board(move);

        int score = minimax(*sim_board, 1, false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== FourxFourUI ====================

FourxFourUI::FourxFourUI()
    : bgf::ConsoleUI<char>(4)
{
}



array<std::shared_ptr<bgf::Player<char>>, 2>
FourxFourUI::setup_players()
{
    auto create_player =
        [this](const string& label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return make_shared<FourxFourAIPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> FourxFourUI::get_human_move(const bgf::Player<char>& player)
{
    int from_x, from_y;
    int to_x, to_y;

    cout << player.get_name()<< " (" << player.get_symbol() << ")\n";

    cout << "Enter source row and column (0 to 3): ";
    cin >> from_x >> from_y;

    cout << "Enter destination row and column (0 to 3): ";
    cin >> to_x >> to_y;

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}