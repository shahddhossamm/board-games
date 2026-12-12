#include "FiveByFiveTicTacToe.h"

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

FiveByFiveAI::FiveByFiveAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}


std::optional<bgf::Move<char>> FiveByFiveAI::choose_move() {
    auto board = dynamic_cast<const FiveByFiveBoard*>(get_board_ptr());
    if (!board) return std::nullopt;

    char symbol = get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';
    auto moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int bestScore = -100000;
    bgf::Move<char> bestMove = moves[0];

    for (const auto& move : moves) {
        auto copy = board->clone();
        if (!copy->update_board(move)) continue;

        auto opponentMoves = copy->get_valid_moves(opponent);
        int worstScore = 100000;

        if (opponentMoves.empty()) {
            auto b = dynamic_cast<const FiveByFiveBoard*>(copy.get());
            worstScore = b->evaluate(symbol);
        } else {
            for (const auto& reply : opponentMoves) {
                auto test = copy->clone();
                if (!test->update_board(reply)) continue;

                auto b = dynamic_cast<const FiveByFiveBoard*>(test.get());
                if (b) worstScore = std::min(worstScore, b->evaluate(symbol));
            }
        }

        if (worstScore > bestScore) {
            bestScore = worstScore;
            bestMove = move;
        }
    }
    return bestMove;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24)
        return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveBoard::count_three(char s) const {
    int count = 0;
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            for (int d = 0; d < 4; ++d) {
                int x = i + 2 * dx[d], y = j + 2 * dy[d];

                if (x < 0 || x >= 5 || y < 0 || y >= 5)
                    continue;

                if (board[i][j] == s &&
                    board[i + dx[d]][j + dy[d]] == s &&
                    board[x][y] == s)
                    ++count;
            }

    return count;
}

int FiveByFiveBoard::evaluate(char symbol) const {
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int score = 0;
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            for (int d = 0; d < 4; ++d) {
                int x = i + 2 * dx[d], y = j + 2 * dy[d];

                if (x < 0 || x >= 5 || y < 0 || y >= 5)
                    continue;

                int mine = 0, theirs = 0;

                for (int k = 0; k < 3; ++k) {
                    char cell = board[i + k * dx[d]][j + k * dy[d]];
                    if (cell == symbol) ++mine;
                    else if (cell == opponent) ++theirs;
                }

                if (theirs == 0)
                    score += (mine == 3 ? 100 : mine == 2 ? 10 : mine == 1 ? 2 : 0);

                if (mine == 0)
                    score -= (theirs == 3 ? 100 : theirs == 2 ? 12 : theirs == 1 ? 2 : 0);
            }

    return score;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    return n_moves >= 24 &&
           count_three(player.get_symbol()) >
           count_three(player.get_symbol() == 'X' ? 'O' : 'X');
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    return n_moves >= 24 &&
           count_three(player.get_symbol()) <
           count_three(player.get_symbol() == 'X' ? 'O' : 'X');
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves >= 24 && count_three('X') == count_three('O');
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);

    return moves;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        auto type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return std::make_shared<FiveByFiveAI>(name, symbol);

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    };

    return {create_player("Player X", 'X'),
            create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>>
FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
