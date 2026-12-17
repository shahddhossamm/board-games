#pragma once
#include "BoardGame_Framework.h"
class MemoryBoard : public bgf::Board<char> {

private :
   static constexpr char BLANK = ' ';

public :
   MemoryBoard();
   bool update_board(const bgf::Move<char> & move) override ;
   std::vector<std::vector<char>> get_display_matrix() const override ;
   bool is_win(const bgf::Player<char> & player) const override ;
   bool is_draw(const bgf::Player<char> & player) const override ;
};

class MemoryUI : public bgf::ConsoleUI<char> {
public:
    MemoryUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players();

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};