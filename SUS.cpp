#include "SUS.h"
#include <limits>
#include <algorithm>
using namespace std;

SUSBoard :: SUSBoard(): bgf::Board<char>(3, 3, ' ')
{
}
unique_ptr<bgf::Board<char>> SUSBoard::clone() const
{
    return make_unique<SUSBoard>(*this);
}
int SUSBoard::get_score_difference(char player_symbol) const
{
    if (player_symbol == 'S')
    {
        return S_score - U_score;
    }

    return U_score - S_score;
}
SUSSmartPlayer::SUSSmartPlayer(string name, char symbol)  : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}
int SUSSmartPlayer::minimax(SUSBoard& state,char current_symbol, char ai_symbol) const
{
    if (state.get_n_moves() == 9)
    {
        return state.get_score_difference(ai_symbol);
    }

    vector<bgf::Move<char>> moves =
        state.get_valid_moves(current_symbol);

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

    char next_symbol = (current_symbol == 'S') ? 'U' : 'S';

    for (const auto& move : moves)
    {
        auto next_state = state.clone();

        SUSBoard* next_board =
            dynamic_cast<SUSBoard*>(next_state.get());

        if (next_board == nullptr || !next_board->update_board(move))
        {
            continue;
        }

        int score = minimax(*next_board, next_symbol, ai_symbol);

        if (maximizing)
        {
            best_score = max(best_score, score);
        }
        else
        {
            best_score = min(best_score, score);
        }
    }

    return best_score;
}
optional<bgf::Move<char>> SUSSmartPlayer::choose_move()
{
    const SUSBoard* current_board =
        dynamic_cast<const SUSBoard*>(get_board_ptr());

    if (current_board == nullptr)
    {
        return nullopt;
    }

    char ai_symbol = get_symbol();

    char opponent_symbol =
        (ai_symbol == 'S') ? 'U' : 'S';

    vector<bgf::Move<char>> moves =
        current_board->get_valid_moves(ai_symbol);

    if (moves.empty())
    {
        return nullopt;
    }

    int best_score = numeric_limits<int>::min();

    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        auto next_state = current_board->clone();

        SUSBoard* next_board = dynamic_cast<SUSBoard*>(next_state.get());

        if (next_board == nullptr || !next_board->update_board(move))
        {
            continue;
        }

        int score = minimax( *next_board, opponent_symbol, ai_symbol);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
int SUSBoard :: count_SUS() const
{
    int count = 0;
    for (int i=0; i<3;i++)
    {
         if (get_cell(i,0)=='S'&& get_cell(i,1)=='U'&& get_cell(i,2)=='S')
         {
            count++;
         }
    }
    for (int j=0; j<3;j++)
    {
         if (get_cell(0,j)=='S'&& get_cell(1,j)=='U'&& get_cell(2,j)=='S')
         {
            count++;
         }
    }
    if (get_cell(0,0)=='S'&& get_cell(1,1)=='U'&& get_cell(2,2)=='S')
    {
        count++;
    }
    if (get_cell(0,2)=='S'&& get_cell(1,1)=='U'&& get_cell(2,0)=='S')
    {
        count++;
    }
    return count; 
}
bool SUSBoard :: update_board (const bgf::Move<char>&move)
{
  int x= move.get_x();
  int y= move.get_y();
  if (x<0||x>=3||y<0||y>=3)
  {
    return false;
  }
  if (get_cell(x,y)!=' ')
  {
    return false;
  }
  char symbol= move.get_symbol();
  if (symbol!='S'&&symbol!='U')
  {
    return false;
  }
  int current_count = count_SUS();
  board[x][y]=symbol;
  n_moves++;
  int new_count = count_SUS();
  int earned_points = new_count - current_count;
  if (symbol=='S')
  {
    S_score+=earned_points;
  }
  if (symbol=='U')
  {
    U_score+=earned_points;
  }
  return true;
}
bool SUSBoard :: is_win (const bgf::Player<char>& player) const
{
    if (n_moves <9)
    {
        return false;
    }
    if (player.get_symbol()=='S'&& S_score>U_score)
    {
        return true;
    }
    if (player.get_symbol()=='U'&& U_score>S_score)
    {
        return true;
    }
    return false;
}
bool SUSBoard :: is_lose (const bgf::Player<char>& player) const
{
    if (n_moves <9)
    {
        return false;
    }
    if (player.get_symbol()=='S'&& S_score<U_score)
    {
        return true;
    }
    if (player.get_symbol()=='U'&& U_score<S_score)
    {
        return true;
    }
    return false;
}
bool SUSBoard :: is_draw (const bgf::Player<char>& player) const
{
    if (n_moves <9)
    {
        return false;
    }
    if (S_score==U_score)
    {
        return true;
    }
    return false;
}
vector<bgf::Move<char>> SUSBoard :: get_valid_moves(char player_symbol) const
{
    vector<bgf::Move<char>> moves;
    for (int i=0;i<3;i++)
    {
        for (int j=0;j<3;j++)
        {
            if (get_cell(i,j)==' ')
            {
               moves.push_back(bgf::Move<char>(i,j,player_symbol));
            }
        }
    }
    return moves;
}
array<shared_ptr<bgf::Player<char>>, 2> SUSUI :: setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    char player1_symbol;
    char player2_symbol;
     if (type1 == bgf::PlayerType::HUMAN)
     {
         cout << "Player 1, please choose your symbol (S/U): ";
         cin >> player1_symbol;
        
         while(player1_symbol!='S'&& player1_symbol!='U')
         {
             cout << "Invalid symbol. Please enter 'S' or 'U': ";
             cin >> player1_symbol;
         }
    
        if (player1_symbol=='S')
        {
            player2_symbol='U';
        }
        else
        {
            player2_symbol='S';
        }
     }  
    else if (type2 == bgf::PlayerType::HUMAN)
    {
        cout << "Player 2, please choose your symbol (S/U): ";
        cin >> player2_symbol;

        while (player2_symbol != 'S' && player2_symbol != 'U')
        {
            cout << "Invalid symbol. Please enter 'S' or 'U': ";
            cin >> player2_symbol;
        }
         if (player2_symbol=='S')
        {
            player1_symbol='U';
        }
        else
        {
            player1_symbol='S';
        }
    }
      else
    {
        player1_symbol = 'S';
        player2_symbol = 'U';
    }
    if (type1 == bgf::PlayerType::RANDOM)
{
    players[0] = make_shared<bgf::RandomPlayer<char>>(
        "Random player 1", player1_symbol
    );
}
else if (type1 == bgf::PlayerType::AI)
{
    players[0] = make_shared<SUSSmartPlayer>(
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
    players[1] = make_shared<SUSSmartPlayer>(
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
    
optional<bgf::Move<char>> SUSUI :: get_human_move (const bgf::Player<char>& player)
{
    int x,y;
    char symbol;
    cout << player.get_name() << " Enter row, column, symbol: ";
    cin >> x >> y >> symbol;
    if (symbol != player.get_symbol())
    {
    cout << player.get_name() << ", please enter your correct symbol." << endl;
    return nullopt;
    }
    return bgf::Move<char>(x, y, symbol);
}
