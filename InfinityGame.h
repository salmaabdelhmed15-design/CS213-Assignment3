#pragma once

#include "BoardGame_Framework.h"
#include <deque>
#include <utility>
#include <vector>


class InfinityBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK =' ';
    static constexpr int MAX_MARKS =6; //3 لكل لاعب
    std::deque<std::pair<int, int>> move_order; //احداثيات العلامات الموجودة 
public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

