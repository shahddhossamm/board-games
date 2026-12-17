#include "BoardGame_Framework.h"
using namespace std;

class FourInARowBoard : public bgf::Board<char>
{
    public:
    FourInARowBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char player_symbol) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
};
class FourInARowSmartPlayer : public bgf::Player<char>
{
private:
    int minimax(FourInARowBoard& state, char current_symbol, char ai_symbol, int depth) const;

public:
    FourInARowSmartPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};
class FourInARowUI : public bgf::ConsoleUI<char>
{
    public:
    FourInARowUI() : bgf::ConsoleUI<char>(6) {}
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(  const bgf::Player<char>& player ) override;
};