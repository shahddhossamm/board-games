#include "Diamond_Game.h"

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