#include "WordTicTacToe.h"
#include <fstream>
#include <iostream>
#include <cctype>
#include <algorithm>
#include <stdexcept>

using namespace std;
using namespace bgf;

WordBoard::WordBoard(const string& dict_file) : Board<char>(SIZE, SIZE, BLANK) {
    load_dictionary(dict_file);
}

void WordBoard::load_dictionary(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open " + filename);
    }

    string word;
    while (file >> word) {
        if (word.length() == 3) {
            for (char& c : word) {
                c = toupper(c);
            }
            dictionary.insert(word);
        }
    }
    file.close();
}

bool WordBoard::is_valid_word(const string& word) const {
    if (word.find(BLANK) != string::npos) return false;
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK || !isalpha(letter)) {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::is_win(const Player<char>& player) const {
    vector<string> lines;

    for (int i = 0; i < SIZE; i++) {
        lines.push_back({ board[i][0], board[i][1], board[i][2] }); 
        lines.push_back({ board[0][i], board[1][i], board[2][i] }); 
    }
    lines.push_back({ board[0][0], board[1][1], board[2][2] });
    lines.push_back({ board[0][2], board[1][1], board[2][0] });

    for (string line : lines) {
        if (is_valid_word(line)) return true;

        reverse(line.begin(), line.end());
        if (is_valid_word(line)) return true;
    }
    return false;
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return (n_moves == SIZE * SIZE && !is_win(player));
}

vector<Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == BLANK) {
                for (char c = 'A'; c <= 'Z'; c++) {
                    moves.push_back(Move<char>(i, j, c));
                }
            }
        }
    }
    return moves;
}


WordUI::WordUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> WordUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char symbols[2] = { '1', '2' };

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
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

optional<Move<char>> WordUI::get_human_move(const Player<char>& player) {
    int x, y;
    char letter;
    cout << player.get_name() << ", enter row (0-2), column (0-2), and a letter: ";
    if (!(cin >> x >> y >> letter)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(x, y, letter);
}