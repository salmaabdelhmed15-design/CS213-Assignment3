#include "NumericalGame.h"
bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int row = move.get_x(), col = move.get_y(), num = move.get_symbol();
    if (!in_bounds(row, col) || board[row][col] != 0) return false;
    if (num < 1 || num > 9 || used_nums.count(num)) return false;
    board[row][col] = num;
    used_nums.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; i++) {
        if (sum15(board[i][0], board[i][1], board[i][2])) return true;
        if (sum15(board[0][i], board[1][i], board[2][i])) return true;
    }
    return sum15(board[0][0], board[1][1], board[2][2]) ||
           sum15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    for (int n = (symbol == 1 ? 1 : 2); n <= 9; n += 2)
        if (!used_nums.count(n))
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    if (board[i][j] == 0) moves.emplace_back(i, j, n);
    return moves;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto make = [this](const std::string& label, int sym) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        if (prompt_player_type(label) == bgf::PlayerType::HUMAN)
            return std::make_shared<bgf::Player<int>>(name, sym, bgf::PlayerType::HUMAN);
        return std::make_shared<bgf::RandomPlayer<int>>(name, sym);
    };
    return { make("Player 1 (odd numbers)", 1), make("Player 2 (even numbers)", 2) };
}
std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& p) {
    int x, y, n;
    std::cout << "\n" << p.get_name() << (p.get_symbol() == 1 ? " [1,3,5,7,9]" : " [2,4,6,8]")
              << ", enter row col number: ";
    while (!(std::cin >> x >> y >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row col number: ";
    }
    if (n % 2 != p.get_symbol() % 2) return std::nullopt;
    return bgf::Move<int>(x, y, n);
}
