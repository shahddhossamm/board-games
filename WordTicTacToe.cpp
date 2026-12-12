#include "WordTicTacToe.h"
#include <cctype>
#include <fstream>

WordBoard::WordBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;

    while (file >> word) {
        if (word.size() == 3) {
            for (char& c : word)
                c = std::toupper(static_cast<unsigned char>(c));
            dictionary.insert(word);
        }
    }
}

bool WordBoard::is_valid_word(const std::string& word) const {
    if (word.find(BLANK) != std::string::npos)
        return false;

    std::string reversed(word.rbegin(), word.rend());
    return dictionary.count(word) || dictionary.count(reversed);
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char c = std::toupper(static_cast<unsigned char>(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != BLANK ||
        !std::isalpha(static_cast<unsigned char>(c)))
        return false;

    board[x][y] = c;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_word({board[i][0], board[i][1], board[i][2]}) ||
            is_valid_word({board[0][i], board[1][i], board[2][i]}))
            return true;
    }

    return is_valid_word({board[0][0], board[1][1], board[2][2]}) ||
           is_valid_word({board[0][2], board[1][1], board[2][0]});
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                for (char c = 'A'; c <= 'Z'; ++c)
                    moves.emplace_back(i, j, c);

    return moves;
}

WordSmartAI::WordSmartAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> WordSmartAI::choose_move() {
    auto board = dynamic_cast<const WordBoard*>(get_board_ptr());
    if (!board) return std::nullopt;

    auto moves = board->get_valid_moves('A');
    if (moves.empty()) return std::nullopt;

    std::vector<bgf::Move<char>> bestMoves;
    int minThreats = 100000;

    for (const auto& move : moves) {
        auto copy = board->clone();
        auto test = dynamic_cast<WordBoard*>(copy.get());

        if (!test || !test->update_board(move)) continue;

        if (test->is_win(*this))
            return move;

        int threats = 0;

        for (const auto& reply : test->get_valid_moves('A')) {
            auto next = test->clone();
            auto opponent = dynamic_cast<WordBoard*>(next.get());

            if (opponent && opponent->update_board(reply) &&
                opponent->is_win(*this))
                ++threats;
        }

        if (threats < minThreats) {
            minThreats = threats;
            bestMoves.clear();
        }

        if (threats == minThreats)
            bestMoves.push_back(move);
    }

    if (bestMoves.empty()) return std::nullopt;
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, bestMoves.size() - 1);
    return bestMoves[dist(gen)];
}

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        auto type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<WordSmartAI>(name, symbol);

        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {create_player("Player 1", '1'),
            create_player("Player 2", '2')};
}

std::optional<bgf::Move<char>>
WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name()
              << ", enter x (0-2), y (0-2), and a letter (A-Z): ";

    while (!(std::cin >> x >> y >> letter) ||
           x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and a valid letter: ";
    }
    return bgf::Move<char>(
        x, y, std::toupper(static_cast<unsigned char>(letter)));
}
