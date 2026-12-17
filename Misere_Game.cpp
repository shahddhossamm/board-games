#include "Misere_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

MisereBoard::MisereBoard()
  : bgf::Board<char>(3,3,BLANK){
   }
bool MisereBoard::update_board(const bgf::Move<char> & move){

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
   
    if (!in_bounds(x,y) || board [x][y] != BLANK) {
        return false ;
    }
    board [x][y] = sym ;
    ++n_moves ;
    return true ;
    }
bool MisereBoard::is_lose(const bgf :: Player<char> & player) const {
    char s = player.get_symbol() ;

for (int i=0 ; i<3 ; i++){
  if((board [i][0] == s && board [i][1] == s && board [i][2] == s) || (board [0][i] ==s && board [1][i] ==s && board [2][i] == s )){
    return true ;
  }
}
  return (board [0][0] == s && board [1][1] == s && board [2][2] == s) ||
     (board [0][2] == s && board [1][1] == s && board [2][0] == s);
}
bool MisereBoard::is_win(const bgf :: Player<char> & player) const {
  return false ;
}
bool MisereBoard::is_draw(const bgf::Player<char> & player) const {
    return n_moves == 9 && !is_lose(player);
}
bool MisereBoard::undo_move(const bgf :: Move<char> & move) {
   int x = move.get_x();
   int y = move.get_y() ;
  
   if (!in_bounds(x,y) || board[x][y] != move.get_symbol()) {
    return false;
}
        board [x][y] = BLANK ;
        --n_moves ;
        return true ;
}
std::unique_ptr<bgf::Board<char>>MisereBoard::clone() const {
  return std::make_unique<MisereBoard>(*this) ;
}
std::vector<bgf::Move<char>>MisereBoard::get_valid_moves(char symbol) const {
std::vector<bgf::Move<char>> moves ;
 for(int i = 0 ; i<3 ; i++){
  for(int j = 0 ; j<3 ; j++){
    if (board [i][j] == BLANK) {
    moves.push_back(bgf::Move<char>(i,j,symbol)); 
    }
  }
}
  return moves ;
}
MisereSmartPlayer::MisereSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
    }
      std::optional<bgf::Move<char>> MisereSmartPlayer::choose_move() {
        if (boardPtr == nullptr) {
            return std::nullopt;
        }
      std::vector<bgf::Move<char>>moves = boardPtr->get_valid_moves(symbol);
        if (moves.empty()) {
            return std::nullopt;
        }
       int bestScore = -100000;
       std::optional<bgf::Move<char>> bestMove;
        for (const auto& move : moves) {
            std::unique_ptr<bgf::Board<char>> newBoard = boardPtr->clone();
            if (newBoard == nullptr) {
                return std::nullopt;
            }
            if (!newBoard->update_board(move)) {
                continue;
            }
            char opponent = (symbol == 'X') ? 'O' : 'X';
            int score = minimax(*newBoard, opponent, 1);
            if (score > bestScore) {
                bestScore = score;
                bestMove = move;
            }
        }
        return bestMove;
    }
int MisereSmartPlayer::minimax(const bgf::Board<char>& board, char currentSymbol, int depth) const {
    const auto& matrix = board.get_board_matrix();
    char aiSymbol = symbol;
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';
    auto has_line = [&](char s) {
        for (int i = 0; i < 3; i++) {
            if ((matrix[i][0] == s &&
                 matrix[i][1] == s &&
                 matrix[i][2] == s) ||
                (matrix[0][i] == s &&
                 matrix[1][i] == s &&
                 matrix[2][i] == s)) {
                return true;
            }
        }
        return
            (matrix[0][0] == s &&
             matrix[1][1] == s &&
             matrix[2][2] == s) ||
            (matrix[0][2] == s &&
             matrix[1][1] == s &&
             matrix[2][0] == s);
    };
    if (has_line(aiSymbol)) {
        return -10 + depth;
    }
    if (has_line(opponent)) {
        return 10 - depth;
    }
    std::vector<bgf::Move<char>> moves =
        board.get_valid_moves(currentSymbol);
    if (moves.empty()) {
        return 0;
    }
    bool maximizing = (currentSymbol == aiSymbol);
    int bestScore = maximizing ? -100000 : 100000;
    for (const auto& move : moves) {
        std::unique_ptr<bgf::Board<char>> newBoard =
            board.clone();
        if (newBoard == nullptr) {
            return 0;
        }
        if (!newBoard->update_board(move)) {
            continue;
        }
        char nextSymbol =
            (currentSymbol == 'X') ? 'O' : 'X';
        int score = minimax(
            *newBoard,
            nextSymbol,
            depth + 1
        );
        if (maximizing) {
            bestScore = std::max(bestScore, score);
        } else {
            bestScore = std::min(bestScore, score);
        }
    }
    return bestScore;
}
MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MisereSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
 