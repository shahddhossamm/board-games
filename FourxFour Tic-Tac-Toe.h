#include"BoardGame_Framework.h"

using namespace std;

class FourxFourXO : public bgf::Board<char>
{
    public : 
        FourxFourXO();
        bool update_board(const bgf::Move<char>& move)override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        
};
class FourxFourUI : public bgf::ConsoleUI<char>
{
    public:
        FourxFourUI();
        array <shared_ptr<bgf::Player<char>>, 2>setup_players()override;
        optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
        
};