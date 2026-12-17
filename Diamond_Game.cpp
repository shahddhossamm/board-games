#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard()
  : bgf::Board<char>(5,5,BLANK){
   }
bool DiamondBoard::update_board(const bgf::Move<char> & move){

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol(); 
    
    if (!in_bounds(x,y) || board [x][y] != BLANK) {
        return false ;
    }
    if((x == 0 || x == 4) && y != 2) {
        return false ;
    }
    if((x == 1 || x == 3) && (y < 1 || y > 3)) {
        return false ;
    }
    board [x][y] = sym ;
    ++n_moves ;
    return true ;
}
bool DiamondBoard::is_win(const bgf :: Player<char> & player) const {
    char sym = player.get_symbol() ;
    int deltaX[4] = {0,1,1,1} ;
    int deltaY[4] = {1,0,1,-1} ;
    bool HasThree [4] = {false} ;
    bool HasFour [4] = {false} ;

    for(int i =0 ; i<5 ; i++){
      for(int j = 0 ; j<5 ; j++){
        if(board[i][j] != sym)
          continue ;
    
        for(int d = 0 ; d<4 ; d++) {
          bool three = true ;
          bool four = true ;
          for(int k = 0 ; k<3 ; k++){
              int r = i + (k*deltaX[d]);
              int c = j + (k*deltaY[d]);
    if(!in_bounds(r,c)|| board[r][c] != sym)
       three = false ;
      }

    for(int k = 0 ; k<4 ; k++){
       int r = i + (k*deltaX[d]);
       int c = j + (k*deltaY[d]);
       if(!in_bounds(r,c)|| board[r][c] != sym)
       four = false ;
      }
       if (three) HasThree[d] = true ;
       if (four) HasFour[d] = true ;
    }
}
    }

    for(int a = 0 ; a<4 ; a++){
      for(int b = 0 ; b<4 ; b++){
        if(a!=b && HasThree[a] && HasFour[b]){
            return true ;
        }
    }
}
     return false ;
}
bool DiamondBoard::is_draw(const bgf :: Player<char> & player) const {
    return n_moves == 13 && !is_win (player) ;
}
bool DiamondBoard::undo_move(const bgf :: Move<char> & move) {
  int x = move.get_x() ;
  int y = move.get_y() ;
  
  if(!in_bounds(x,y) || board[x][y] != move.get_symbol())
  return false ;
  board[x][y] = BLANK ;
  --n_moves ;
  return true ;
 }
std::unique_ptr<bgf::Board<char>>DiamondBoard::clone() const {
   auto copy = std::make_unique<DiamondBoard>() ;
   copy->board = board ;
   copy->n_moves = n_moves ;
   return copy ;
}
std::vector<bgf::Move<char>>DiamondBoard::get_valid_moves(char symbol) const {
std::vector<bgf::Move<char>>moves ;
   for(int i = 0 ; i<5 ; i++){
    for(int j = 0 ; j<5 ; j++){
      bool isvalidCell = true ;
      
      if((i==0 || i==4) && j!=2)
        isvalidCell = false;
    
      if((i==1 || i==3) && (j<1 || j>3))
        isvalidCell = false ;
      
      if(isvalidCell && board[i][j] == BLANK)
       moves.emplace_back(i,j,symbol);
    }
}
return moves ;
}
DiamondSmartPlayer::DiamondSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}
std::optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    if (this->boardPtr == nullptr) return std::nullopt;
    auto board = this->boardPtr->clone();

    if (board == nullptr) {
    return std::nullopt;
}

auto moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int bestScore = -1000;
    std::optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {
       auto newBoard = board->clone();

if (newBoard == nullptr) {
    return std::nullopt;
}

if (!newBoard->update_board(move)) {
    continue;
}
        int score = minimax(*newBoard, (this->symbol == 'X' ? 'O' : 'X'), 0, -100000, 100000);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}
int DiamondSmartPlayer::minimax(const bgf::Board<char>& board, char currentSymbol, int depth, int alpha, int beta) const {
    char opponent = (currentSymbol == 'X' ? 'O' : 'X');

    auto has_diamond_win = [&](char symbol) {
        const auto& cells = board.get_board_matrix();

        int deltaX[4] = {0, 1, 1, 1};
        int deltaY[4] = {1, 0, 1, -1};

        bool hasThree[4] = {false};
        bool hasFour[4] = {false};

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (cells[i][j] != symbol) continue;

                for (int d = 0; d < 4; d++) {
                    bool three = true;
                    bool four = true;

                    for (int k = 0; k < 3; k++) {
                        int r = i + k * deltaX[d];
                        int c = j + k * deltaY[d];

                        if (r < 0 || r >= 5 || c < 0 || c >= 5 || cells[r][c] != symbol)
                            three = false;
                    }

                    for (int k = 0; k < 4; k++) {
                        int r = i + k * deltaX[d];
                        int c = j + k * deltaY[d];

                        if (r < 0 || r >= 5 || c < 0 || c >= 5 || cells[r][c] != symbol)
                            four = false;
                    }

                    if (three) hasThree[d] = true;
                    if (four) hasFour[d] = true;
                }
            }
        }

        for (int a = 0; a < 4; a++) {
            for (int b = 0; b < 4; b++) {
                if (a != b && hasThree[a] && hasFour[b])
                    return true;
            }
        }

        return false;
    };

    if (has_diamond_win(this->symbol))
        return 10 - depth;

    if (has_diamond_win(opponent))
        return depth - 10;

    auto moves = board.get_valid_moves(currentSymbol);

    if (moves.empty())
        return 0;

    if (currentSymbol == this->symbol) {
        int bestScore = -1000;

        for (const auto& move : moves) {
            auto newBoard = board.clone();
            newBoard->update_board(move);

            int score = minimax(*newBoard, opponent, depth + 1, alpha, beta);
             bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);

if (beta <= alpha)
    break;
        }

        return bestScore;
    }
    else {
        int bestScore = 1000;

        for (const auto& move : moves) {
            auto newBoard = board.clone();
            newBoard->update_board(move);

            int score = minimax(*newBoard, opponent, depth + 1, alpha, beta);
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);

if (beta <= alpha)
    break;
        }

        return bestScore;
    }
}
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondSmartPlayer>(name, symbol);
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
std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}