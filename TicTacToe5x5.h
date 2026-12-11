#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class Board5x5 : public bgf::Board<char> {
private:
    static const char BLANK = ' ';
    static const int SIZE = 5;
    static const int MAX_MOVES = 24;

    int count_three_in_a_row(char symbol) const;
    int score_difference(char symbol) const;

public:
    Board5x5();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class UI5x5 : public bgf::ConsoleUI<char> {
public:
    UI5x5();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
