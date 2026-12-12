#pragma once
#include "BoardGame_Framework.h"

class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MisereSmartPlayer : public bgf::Player<char> {
public:
    MisereSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int minimax(const bgf::Board<char>& board, char currentSymbol, int depth) const;
};