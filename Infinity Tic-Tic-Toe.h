#pragma once

#include "BoardGame_Framework.h"
#include<array>
#include <optional>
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
        vector <bgf::Move<char>> get_valid_moves(char symbol)const override;
        bool is_win_for_symbol(char symbol)const;
};
class InfinityXOConsoleUI : public bgf::ConsoleUI<char>
{
    public:
        InfinityXOConsoleUI();
        array<shared_ptr<bgf::Player<char>>,2>setup_players() override;
        optional<bgf::Move<char>>get_human_move(const bgf::Player<char>& player) override;
};