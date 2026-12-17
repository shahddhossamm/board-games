#include "BoardGame_Framework.h"
#include "Infinity Tic-Tic-Toe.h"
#include "NumericalTicTacToe.h"
#include "Memory Tic-Tac-Toe.h"
#include "FiveByFiveTicTacToe.h"
#include "WordTicTacToe.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "XO_Game.h"
#include "Pyramid Tic-Tac-Toe.h"
#include "FourxFour Tic-Tac-Toe.h"
#include "SUS.h"
#include "Four_in_a_row.h"

#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void play_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = make_shared<InfinityXOConsoleUI>();
    auto board = make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = make_shared<NumericalTicTacToeUI>();
    auto board = make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = make_shared<MemoryUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto board = make_shared<FiveByFiveBoard>();
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>("dic.txt");
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_misere() {
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = make_shared<DiamondConsoleUI>();
    auto board = make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<PyramidXO>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_four_by_four() {
    auto ui = make_shared<FourxFourUI>();
    auto board = make_shared<FourxFourXO>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = make_shared<SUSUI>();
    auto board = make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = make_shared<FourInARowUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {

    while (true) {

        cout << "\n==============================\n"
             << "     FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. Numerical Tic-Tac-Toe\n"
             << "3. Infinity Tic-Tac-Toe\n"
             << "4. Memory Tic-Tac-Toe\n"
             << "5. FiveByFive Tic-Tac-Toe\n"
             << "6. Word Tic-Tac-Toe\n"
             << "7. Misere Tic-Tac-Toe\n"
             << "8. Diamond Tic-Tac-Toe\n"
             << "9. Pyramid Tic-Tac-Toe\n"
             << "10. Four by Four Tic-Tac-Toe\n"
             << "11. SUS\n"
             << "12. Four in a Row\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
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

            case 4:
                play_memory();
                break;

            case 5:
                play_five_by_five();
                break;

            case 6:
                play_word();
                break;

            case 7:
                play_misere();
                break;

            case 8:
                play_diamond();
                break;

            case 9:
                play_pyramid();
                break;

            case 10:
                play_four_by_four();
                break;

            case 11:
                play_sus();
                break;

            case 12:
                play_four_in_a_row();
                break;

            case 0:
                cout << "Thank you for playing!\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
     
    return 0;
}
