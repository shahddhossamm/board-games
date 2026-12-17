#include "Four_in_a_row.h"
#include <limits>
#include <algorithm>
using namespace std;

FourInARowBoard :: FourInARowBoard() : bgf::Board<char>(6, 7, ' ')
{
}
unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const
{
    return make_unique<FourInARowBoard>(*this);
}
FourInARowSmartPlayer::FourInARowSmartPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}
int FourInARowSmartPlayer::minimax( FourInARowBoard& state, char current_symbol,char ai_symbol, int depth) const
{
    const int MAX_DEPTH = 5;
    char opponent_symbol;

    if (ai_symbol == 'X')
    {
        opponent_symbol = 'O';
    }
    else
    {
        opponent_symbol = 'X';
    }

    bgf::Player<char> ai_player("AI", ai_symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent_player("Opponent", opponent_symbol, bgf::PlayerType::AI);

    if (state.is_win(ai_player))
        return 100000 - depth;

    if (state.is_win(opponent_player))
        return -100000 + depth;

    if (state.is_draw(ai_player))
        return 0;

    auto evaluate = [&]() -> int
    {
        int score = 0;

        auto score_window = [&](char a, char b, char c, char d)
        {
            char cells[4] = {a, b, c, d};
            int ai_count = 0;
            int opponent_count = 0;
            int empty_count = 0;

            for (char cell : cells)
            {
                if (cell == ai_symbol)
                    ai_count++;
                else if (cell == opponent_symbol)
                    opponent_count++;
                else
                    empty_count++;
            }

            if (ai_count == 3 && empty_count == 1)
                return 100;

            if (ai_count == 2 && empty_count == 2)
                return 10;

            if (opponent_count == 3 && empty_count == 1)
                return -120;

            if (opponent_count == 2 && empty_count == 2)
                return -10;

            return 0;
        };

        for (int i = 0; i < 6; i++)
        {
            if (state.get_cell(i, 3) == ai_symbol)
                score += 3;
            else if (state.get_cell(i, 3) == opponent_symbol)
                score -= 3;
        }

        for (int i = 0; i < 6; i++)
        {
            for (int j = 0; j <= 3; j++)
            {
                score += score_window(
                    state.get_cell(i, j),
                    state.get_cell(i, j + 1),
                    state.get_cell(i, j + 2),
                    state.get_cell(i, j + 3)
                );
            }
        }

        for (int i = 0; i <= 2; i++)
        {
            for (int j = 0; j < 7; j++)
            {
                score += score_window(
                    state.get_cell(i, j),
                    state.get_cell(i + 1, j),
                    state.get_cell(i + 2, j),
                    state.get_cell(i + 3, j)
                );
            }
        }

        for (int i = 0; i <= 2; i++)
        {
            for (int j = 0; j <= 3; j++)
            {
                score += score_window(
                    state.get_cell(i, j),
                    state.get_cell(i + 1, j + 1),
                    state.get_cell(i + 2, j + 2),
                    state.get_cell(i + 3, j + 3)
                );
            }
        }

        for (int i = 3; i < 6; i++)
        {
            for (int j = 0; j <= 3; j++)
            {
                score += score_window(
                    state.get_cell(i, j),
                    state.get_cell(i - 1, j + 1),
                    state.get_cell(i - 2, j + 2),
                    state.get_cell(i - 3, j + 3)
                );
            }
        }

        return score;
    };

    if (depth >= MAX_DEPTH)
        return evaluate();

    vector<bgf::Move<char>> moves = state.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate();

    bool maximizing = (current_symbol == ai_symbol);
    int best_score;
    if (maximizing)
    {
    best_score = numeric_limits<int>::min();
    }
    else
    {
    best_score = numeric_limits<int>::max();
    }

   char next_symbol;

    if (current_symbol == ai_symbol)
    {
    next_symbol = opponent_symbol;
    }
    else
    {
    next_symbol = ai_symbol;
    }

    for (const auto& move : moves)
    {
        auto next_state = state.clone();

        auto* next_board = dynamic_cast<FourInARowBoard*>(next_state.get());

        if (next_board == nullptr)
            continue;

        if (!next_board->update_board(move))
            continue;

        int score = minimax( *next_board,next_symbol,ai_symbol,depth + 1);
        if (maximizing)
            best_score = max(best_score, score);
        else
            best_score = min(best_score, score);
    }

    return best_score;
}
optional<bgf::Move<char>> FourInARowSmartPlayer::choose_move()
{
    const FourInARowBoard* current_board = dynamic_cast<const FourInARowBoard*>(get_board_ptr());

    if (current_board == nullptr)
    {
        return nullopt;
    }

    char ai_symbol = get_symbol();
    char opponent_symbol;

    if (ai_symbol == 'X')
    {
        opponent_symbol = 'O';
    }
    else
    {
        opponent_symbol = 'X';
    }

    vector<bgf::Move<char>> moves = current_board->get_valid_moves(ai_symbol);

    if (moves.empty())
    {
        return nullopt;
    }

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        auto next_state = current_board->clone();

        FourInARowBoard* next_board = dynamic_cast<FourInARowBoard*>(next_state.get());

        if (next_board == nullptr || !next_board->update_board(move))
        {
            continue;
        }

        int score = minimax( *next_board, opponent_symbol, ai_symbol, 1);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
bool FourInARowBoard :: update_board (const bgf::Move<char>&move)
{
    int y= move.get_y();
    if (y<0||y>=7)
    {
        return false;
    }
    char symbol= move.get_symbol();
    if (symbol!='X'&&symbol!='O')
    {
        return false;
    }
    for (int i=5;i>=0;i--)
    {
        if (get_cell(i,y)==' ')
        {
            board[i][y]=symbol;
            n_moves++;
            return true;
        }
    }
    return false;
}
bool FourInARowBoard :: is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (get_cell(i,j) != symbol)
            {
                continue;
            }

            if (j <= 3 && get_cell(i,j+1) == symbol && get_cell(i,j+2) == symbol && get_cell(i,j+3) == symbol)
            {
                return true;
            }

            if (i <= 2 &&   get_cell(i+1,j) == symbol && get_cell(i+2,j) == symbol && get_cell(i+3,j) == symbol)
            {
                return true;
            }

            if (i <= 2 && j <= 3 && get_cell(i+1,j+1) == symbol && get_cell(i+2,j+2) == symbol && get_cell(i+3,j+3) == symbol)
            {
                return true;
            }

            if (i >= 3 && j <= 3 && get_cell(i-1,j+1) == symbol &&  get_cell(i-2,j+2) == symbol &&  get_cell(i-3,j+3) == symbol)
            {
                return true;
            }
        }
    }

    return false;
}
bool FourInARowBoard :: is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 42;
}    
vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char player_symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int j = 0; j < 7; j++)
    {
        if (get_cell(0, j) == ' ')
        {
            moves.push_back(bgf::Move<char>(0, j, player_symbol));
        }
    }

    return moves;
}
array<shared_ptr<bgf::Player<char>>, 2> FourInARowUI :: setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    char player1_symbol;
    char player2_symbol;

    if (type1 == bgf::PlayerType::HUMAN)
    {
        player1_symbol = 'X';
        player2_symbol = 'O';
    }
    else if (type2 == bgf::PlayerType::HUMAN)
    {
        player2_symbol = 'O';
        player1_symbol = 'X';
    }
    else
    {
        player1_symbol = 'X';
        player2_symbol = 'O';
    }

    if (type1 == bgf::PlayerType::RANDOM)
    {
        players[0] = make_shared<bgf::RandomPlayer<char>>(
            "Random player 1", player1_symbol
        );
    }
    else if (type1 == bgf::PlayerType::AI)
    {
        players[0] = make_shared<FourInARowSmartPlayer>(
            "Smart AI 1", player1_symbol
        );
    }
    else
    {
        string name1 = prompt_player_name("Player 1");

        players[0] = make_shared<bgf::Player<char>>(
            name1, player1_symbol, bgf::PlayerType::HUMAN
        );
    }

    if (type2 == bgf::PlayerType::RANDOM)
    {
        players[1] = make_shared<bgf::RandomPlayer<char>>(
            "Random player 2", player2_symbol
        );
    }
    else if (type2 == bgf::PlayerType::AI)
    {
        players[1] = make_shared<FourInARowSmartPlayer>(
            "Smart AI 2", player2_symbol
        );
    }
    else
    {
        string name2 = prompt_player_name("Player 2");

        players[1] = make_shared<bgf::Player<char>>(
            name2, player2_symbol, bgf::PlayerType::HUMAN
        );
    }

    return players;
}
optional<bgf::Move<char>> FourInARowUI :: get_human_move(const bgf::Player<char>& player)
{
    int column;

    cout << player.get_name() << " Enter column : ";
    cin >> column;

    if (column < 0 || column >= 7)
    {
        cout << "Invalid column. Please choose from 0 to 6." << endl;
        return nullopt;
    }

    return bgf::Move<char>(0, column, player.get_symbol());
}