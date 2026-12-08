#include "BoardGame_Framework.h"
#include"Infinity Tic-Tic-Toe.h"
#include"NumericalTicTacToe.h"
#include "XO_Game.h"
#include <iostream>
#include <limits>
#include <memory>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical(){
    auto ui = std::make_shared<NumericalTicTacToeUI>();
    auto board = std::make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();

}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Tic-Tac-Toe\n"
            << "3. Infinity Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            play_xo();
            break;

        case 2:
            play_numerical();
            break;

        case 3:
            play_infinity();
            break;

        case 0:
            return 0;

        default:
            std::cout << "Invalid choice. Try again.\n";
        }
    }
}