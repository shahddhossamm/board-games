#include "BoardGame_Framework.h"
using namespace std;

class InfinityXOBoard : public bgf::Board<char>
{
    private:
        static constexpr char BLANK = ' ';
        vector<bgf::Move<char>> moveHistory;
    public:
        InfinityXOBoard();
        bool update_board(const bgf::Move<char>& move)override;
        bool is_win(const bgf::Player<char>& player)const override;
        bool is_draw(const bgf::Player<char>& player)const override;
        bool undo_move(const bgf::Move<char>& move)override;
        vector <bgf::Move<char>> get_valid_moves(char symbol)const override;
        
};
