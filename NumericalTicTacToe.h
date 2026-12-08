#include "BoardGame_Framework.h"
using namespace std;

class NumericalTicTacToeBoard : public bgf::Board<int>
{
    public:
    NumericalTicTacToeBoard();
    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    vector<bgf::Move<int>> get_valid_moves(int player_symbol) const override;
};
class NumericalTicTacToeUI : public bgf::ConsoleUI<int>
{
    public:
    NumericalTicTacToeUI() : bgf::ConsoleUI<int>(3) {}
    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    optional<bgf::Move<int>> get_human_move(  const bgf::Player<int>& player ) override;

};