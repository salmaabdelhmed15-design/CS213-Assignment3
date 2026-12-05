#include "InfinityGame.h"

InfinityBoard::InfinityBoard(): bgf::Board<char>(3,3,BLANK) {}

bool InfinityBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] !=BLANK){
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    move_order.push_back({x,y});
    if(move_order.size() > MAX_MARKS){
        auto [old_x, old_y] =move_order.front();
        move_order.pop_front();
        board[old_x][old_y] = BLANK;
    }
    return true;
    

}
bool InfinityBoard::is_win(const bgf::Player<char>& player) const{
    char s = player.get_symbol();
    for (int i = 0; i < 3;++i){
        if ((board[i][0] == s && board[i][1] == s && board[i][2] ==s )||
            (board[0][i] == s && board[1][i] == s && board[2][i] ==s)){
            return true;
        }
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] ==s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] ==s);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const{
    return false;
}


std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    for(int i= 0; i< rows;++i){
        for(int j= 0 ; j< columns;++j){
             if(board[i][j] == BLANK){
                moves.emplace_back(i, j, symbol);

             }
        }
    }
    return moves;

}