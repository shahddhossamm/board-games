#include "BoardGame_Framework.h"
using namespace std;

class PyramidXO :public bgf::Board<char>
{
public:
    PyramidBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidUI: public bgf::ConsoleUI<char>
{
public:
    PyramidUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};