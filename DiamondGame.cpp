#include "DiamondGame.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard(): bgf::Board<char>(7,7)
{
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_inside_diamond(r, c)) {
                board[r][c] = BLANK;
            } else {
                board[r][c] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns) {
        return false;
    }
    if (!is_inside_diamond(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool DiamondBoard::has_line_in_direction(char sym, int dr, int dc, int target_len) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != sym) continue;

            int count = 0;
            int curr_r = r;
            int curr_c = c;

            while (curr_r >= 0 && curr_r < rows &&
                   curr_c >= 0 && curr_c < columns &&
                   board[curr_r][curr_c] == sym) {
                count++;
                if (count >= target_len) {
                    return true;
                }
                curr_r += dr;
                curr_c += dc;
            }
        }
    }
    return false;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || !is_inside_diamond(x, y)) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const{
    char sym = player.get_symbol();

    const int dirs[4][2] = {
        {0, 1},   // Horizontal
        {1, 0},   // Vertical
        {1, 1},   // Main Diagonal
        {1, -1}   // Anti-Diagonal
    };

    bool has3[4] = {false, false, false, false};
    bool has4[4] = {false, false, false, false};

    for (int d = 0; d < 4; ++d) {
        has3[d] = has_line_in_direction(sym, dirs[d][0], dirs[d][1], 3);
        has4[d] = has_line_in_direction(sym, dirs[d][0], dirs[d][1], 4);
    }

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (i != j && has3[i] && has4[j]) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondMinimax ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::evaluate_board(const bgf::Board<char>& sim_board) const {
    const auto& grid = sim_board.get_display_matrix();
    char opp = opponent_symbol();
    int score = 0;

    if (grid[3][3] == this->symbol) score += 6;
    else if (grid[3][3] == opp) score -= 6;

    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            char cell = grid[r][c];
            if (cell != this->symbol && cell != opp) continue;

            int mult = (cell == this->symbol) ? 1 : -1;
            for (int d = 0; d < 4; ++d) {
                int len = 1;
                int nr = r + dirs[d][0];
                int nc = c + dirs[d][1];
                while (nr >= 0 && nr < 7 && nc >= 0 && nc < 7 && grid[nr][nc] == cell) {
                    len++;
                    nr += dirs[d][0];
                    nc += dirs[d][1];
                }
                if (len == 2) score += 3 * mult;
                else if (len == 3) score += 15 * mult;
                else if (len >= 4) score += 30 * mult;
            }
        }
    }
    return score;
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int max_depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth >= max_depth) {
        return evaluate_board(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, alpha, beta, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, alpha, beta, true);
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int max_depth = (candidates.size() > 14) ? 3 : 5;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = candidates[0];
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, max_depth, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const
{
if (matrix.empty()) return;

    std::cout << "\n     ";
    for (int c = 0; c < 7; ++c) {
        std::cout << " " << c << "  ";
    }
    std::cout << "\n";

    for (int r = 0; r < 7; ++r) {
        std::cout << "  " << r << "  ";
        for (int c = 0; c < 7; ++c) {
            if (matrix[r][c] == '#') {
                std::cout << "    ";
            } else {
                char cell = (matrix[r][c] == ' ') ? '.' : matrix[r][c];
                std::cout << "[" << cell << "] ";
            }
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}
