#include "TicTacToe5x5.h"
#include <iostream>

using namespace std;
using namespace bgf;

Board5x5::Board5x5() : Board<char>(SIZE, SIZE, BLANK) {}

bool Board5x5::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= MAX_MOVES) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

int Board5x5::count_three_in_a_row(char sym) const {
    int count = 0;

   
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j <= SIZE - 3; j++) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
                count++;
            if (board[j][i] == sym && board[j + 1][i] == sym && board[j + 2][i] == sym)
                count++;
        }
    }

    
    for (int i = 0; i <= SIZE - 3; i++) {
        for (int j = 0; j <= SIZE - 3; j++) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)
                count++;
            if (board[i][j + 2] == sym && board[i + 1][j + 1] == sym && board[i + 2][j] == sym)
                count++;
        }
    }

    return count;
}
int Board5x5::score_difference(char sym) const {
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(sym) - count_three_in_a_row(opp);
}
bool Board5x5::is_win(const Player<char>& player) const {
    return n_moves == MAX_MOVES && score_difference(player.get_symbol()) > 0;
}

bool Board5x5::is_lose(const Player<char>& player) const {
    return n_moves == MAX_MOVES && score_difference(player.get_symbol()) < 0;
}

bool Board5x5::is_draw(const Player<char>& player) const {
    return n_moves == MAX_MOVES && score_difference(player.get_symbol()) == 0;
}

vector<Move<char>> Board5x5::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    if (n_moves >= MAX_MOVES) return moves;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}


UI5x5::UI5x5() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> UI5x5::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1) + " (" + symbols[i] + ")";
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::AI)
            cout << "Smart AI is not available yet, using Random Computer.\n";

        if (type == PlayerType::HUMAN)
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        else
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

optional<Move<char>> UI5x5::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(x, y, player.get_symbol());
}