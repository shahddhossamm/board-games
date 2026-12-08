#include "NumericalTicTacToe.h"
using namespace std;

NumericalTicTacToeBoard :: NumericalTicTacToeBoard() : bgf::Board<int>(3, 3, 0) 
{
}

bool NumericalTicTacToeBoard :: update_board (const bgf::Move<int>&move)
{
  int x= move.get_x();
  int y= move.get_y();
  if (x<0||x>=3||y<0||y>=3)
  {
    return false;
  }
  if (get_cell(x,y)!=0)
  {
    return false;
  }
  int symbol= move.get_symbol();
  if (symbol<=0||symbol>9)
  {
    return false;
  }

for (int i=0;i<3;i++)
{
    for (int j=0;j<3;j++)
    {
        if (get_cell(i,j)==symbol)
        {
            return false;
        }
    }
}
board[x][y]=symbol;
 n_moves++;
return true;
}

bool NumericalTicTacToeBoard :: is_win (const bgf::Player<int>& player) const
{
 for (int i=0;i<3;i++)
 {
    int sum=0;
    for (int j=0;j<3;j++)
    {
      sum+=get_cell(i,j);
    }
     if (sum==15 && get_cell(i,0) != 0 && get_cell(i,1) != 0 && get_cell(i,2) != 0)
      {
        return true;
      }

 }

 for (int j=0;j<3;j++)
 {
    int sum=0;
    for (int i=0;i<3;i++)
    {
      sum+=get_cell(i,j);
    }
     if (sum==15 && get_cell(0,j) != 0 && get_cell(1,j) != 0 && get_cell(2,j) != 0)
      {
        return true;
      }
 }
 int sum_diag1=get_cell(0,0)+get_cell(1,1)+get_cell(2,2);
 if (sum_diag1==15 && get_cell(0,0) != 0 && get_cell(1,1) != 0 &&  get_cell(2,2) != 0)
 {
    return true;
 }
 int sum_diag2=get_cell(0,2)+get_cell(1,1)+get_cell(2,0);
    if (sum_diag2==15 && get_cell(0,2) != 0 && get_cell(1,1) != 0 && get_cell(2,0) != 0)
    {
        return true;
    }
    
 return false;
}
bool NumericalTicTacToeBoard :: is_draw (const bgf::Player<int>& player) const
{
  return n_moves==9;
}

 vector<bgf::Move<int>> NumericalTicTacToeBoard::get_valid_moves(int player_symbol) const
{
    vector<bgf::Move<int>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (get_cell(i,j) == 0)
            {
                for (int symbol = 1; symbol <= 9; symbol++)
                {
                    if ((player_symbol == 1 && symbol % 2 != 0) ||
                        (player_symbol == 2 && symbol % 2 == 0))
                    {
                        bool symbol_used = false;

                        for (int x = 0; x < 3; x++)
                        {
                            for (int y = 0; y < 3; y++)
                            {
                                if (get_cell(x,y) == symbol)
                                {
                                    symbol_used = true;
                                }
                            }
                        }

                        if (!symbol_used)
                        {
                            moves.push_back(bgf::Move<int>(i,j,symbol));
                        }
                    }
                }
            }
        }
    }

    return moves;
}


array<shared_ptr<bgf::Player<int>>, 2> NumericalTicTacToeUI :: setup_players()
{
    array<shared_ptr<bgf::Player<int>>, 2> players;
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

     while (type1 == bgf::PlayerType::AI)
    {
        cout << "AI is not implemented yet. please Choose again. ";
        type1 = prompt_player_type("Player 1");
    }
    if (type1 == bgf::PlayerType::RANDOM)
    {
        players[0] = make_shared<bgf::RandomPlayer<int>>("Random player 1", 1);
    }
    else
    {
        string name1= prompt_player_name ("player 1");
        players[0] = make_shared<bgf::Player<int>>(name1, 1,bgf::PlayerType::HUMAN);
    }

    while (type2 == bgf::PlayerType::AI)
    {
        cout << "AI is not implemented yet. please Choose again.";
        type2 = prompt_player_type("Player 2");
    }
    if (type2 == bgf::PlayerType::RANDOM)
    {
         players[1] = make_shared<bgf::RandomPlayer<int>>("Random player 2", 2);
    }
    else
    {
        string name2 = prompt_player_name("player 2");
        players[1] = make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    }

    return players;
}
optional<bgf::Move<int>> NumericalTicTacToeUI :: get_human_move (const bgf::Player<int>& player)
{
    int x,y,symbol;
    cout << player.get_name() << ", Enter row, column, symbol: ";
    cin >> x >> y >> symbol;
    if (player.get_symbol()==1 && symbol%2==0)
    {
         cout << player.get_name() << ",Please enter an odd number." << endl;
        return nullopt;
    }
    
    if (player.get_symbol()==2 && symbol%2!=0)
    {
        cout << player.get_name() << ",Please enter an even number." << endl;
        return nullopt;
    }
return bgf::Move<int>(x, y, symbol);
}