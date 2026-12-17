
#define NOMINMAX
#include <windows.h>
#include <memory>
#include <string>
#include <array>
#include <vector>
#include <cctype>
#include <algorithm>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "NumericalTicTacToe.h"
#include "Infinity Tic-Tic-Toe.h"
#include "Memory Tic-Tac-Toe.h"
#include "WordTicTacToe.h"
#include "FiveByFiveTicTacToe.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "SUS.h"
#include "Four_in_a_row.h"
#include "Pyramid Tic-Tac-Toe.h"
#include "FourxFour Tic-Tac-Toe.h"

#define ID_GAME_XO             101
#define ID_GAME_NUMERICAL      102
#define ID_GAME_INFINITY       103
#define ID_GAME_MEMORY         104
#define ID_GAME_WORD           105
#define ID_GAME_FIVE           106
#define ID_GAME_DIAMOND        107
#define ID_GAME_MISERE         108
#define ID_GAME_SUS            109
#define ID_GAME_FOUR_IN_ROW    110
#define ID_GAME_PYRAMID        111
#define ID_GAME_FOUR_BY_FOUR   112
#define ID_EXIT                113

#define ID_AI                  201
#define ID_HUMANS              202
#define ID_BACK                203
#define ID_COMPUTERS           204

#define ID_CELL_START          300
#define ID_NUM_START           600

enum class GameChoice
{
    XO,
    NUMERICAL,
    INFINITY_GAME,
    MEMORY,
    WORD,
    FIVE_BY_FIVE,
    DIAMOND,
    MISERE,
    SUS,
    FOUR_IN_A_ROW,
    PYRAMID,
    FOUR_BY_FOUR
};

HWND g_menuControls[14] = {};
HWND g_gameControls[60] = {};
HWND g_cells[6][7] = {};
HWND g_numButtons[9] = {};

HWND g_statusText = nullptr;

HFONT g_titleFont = nullptr;
HFONT g_cellFont = nullptr;
HFONT g_smallFont = nullptr;

HBRUSH g_backgroundBrush = nullptr;

constexpr COLORREF BG_COLOR = RGB(40, 18, 30);
constexpr COLORREF BUTTON_COLOR = RGB(128, 30, 60);
constexpr COLORREF EXIT_COLOR = RGB(90, 20, 35);
constexpr COLORREF CELL_COLOR = RGB(75, 30, 50);
constexpr COLORREF TEXT_COLOR = RGB(250, 242, 244);

std::unique_ptr<bgf::GameEngine<char>> g_charGame;
std::unique_ptr<bgf::GameEngine<int>> g_numGame;

GameChoice g_selectedGame = GameChoice::XO;

int g_selectedRow = -1;
int g_selectedCol = -1;

bool g_gameOverMessageShown = false;

const int WINDOW_WIDTH = 740;
const int WINDOW_HEIGHT = 760;


// ==================== Memory Random Player ====================

class MemoryRandomPlayer : public bgf::Player<char>
{
public:
    MemoryRandomPlayer(std::string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM)
    {
    }

    std::optional<bgf::Move<char>> choose_move() override
    {
        const bgf::Board<char>* board = get_board_ptr();

        if (!board)
            return std::nullopt;

        std::vector<bgf::Move<char>> moves;

        const auto& matrix = board->get_board_matrix();

        for (int r = 0; r < board->get_rows(); ++r)
        {
            for (int c = 0; c < board->get_columns(); ++c)
            {
                if (matrix[r][c] == ' ')
                    moves.emplace_back(r, c, get_symbol());
            }
        }

        if (moves.empty())
            return std::nullopt;

        static unsigned int seed = GetTickCount();

        seed = seed * 1103515245u + 12345u;

        return moves[seed % moves.size()];
    }
};


// ==================== Game Helpers ====================

bool IsNumerical()
{
    return g_selectedGame == GameChoice::NUMERICAL;
}

bool IsWordGame()
{
    return g_selectedGame == GameChoice::WORD;
}

bool IsPyramid()
{
    return g_selectedGame == GameChoice::PYRAMID;
}

bool IsFourByFour()
{
    return g_selectedGame == GameChoice::FOUR_BY_FOUR;
}

int GetMenuGameId(GameChoice choice)
{
    switch (choice)
    {
    case GameChoice::XO:            return ID_GAME_XO;
    case GameChoice::NUMERICAL:     return ID_GAME_NUMERICAL;
    case GameChoice::INFINITY_GAME: return ID_GAME_INFINITY;
    case GameChoice::MEMORY:        return ID_GAME_MEMORY;
    case GameChoice::WORD:          return ID_GAME_WORD;
    case GameChoice::FIVE_BY_FIVE:  return ID_GAME_FIVE;
    case GameChoice::DIAMOND:       return ID_GAME_DIAMOND;
    case GameChoice::MISERE:        return ID_GAME_MISERE;
    case GameChoice::SUS:           return ID_GAME_SUS;
    case GameChoice::FOUR_IN_A_ROW: return ID_GAME_FOUR_IN_ROW;
    case GameChoice::PYRAMID:       return ID_GAME_PYRAMID;
    case GameChoice::FOUR_BY_FOUR:  return ID_GAME_FOUR_BY_FOUR;
    }

    return ID_GAME_XO;
}


// ==================== Create Character Board ====================

std::shared_ptr<bgf::Board<char>> CreateCharBoard()
{
    switch (g_selectedGame)
    {
    case GameChoice::XO:
        return std::make_shared<XOBoard>();

    case GameChoice::INFINITY_GAME:
        return std::make_shared<InfinityXOBoard>();

    case GameChoice::MEMORY:
        return std::make_shared<MemoryBoard>();

    case GameChoice::WORD:
        return std::make_shared<WordBoard>("dic.txt");

    case GameChoice::FIVE_BY_FIVE:
        return std::make_shared<FiveByFiveBoard>();

    case GameChoice::DIAMOND:
        return std::make_shared<DiamondBoard>();

    case GameChoice::MISERE:
        return std::make_shared<MisereBoard>();

    case GameChoice::SUS:
        return std::make_shared<SUSBoard>();

    case GameChoice::FOUR_IN_A_ROW:
        return std::make_shared<FourInARowBoard>();

    case GameChoice::PYRAMID:
        return std::make_shared<PyramidXO>();

    case GameChoice::FOUR_BY_FOUR:
        return std::make_shared<FourxFourXO>();

    default:
        return nullptr;
    }
}


// ==================== Create Character AI ====================

std::shared_ptr<bgf::Player<char>> CreateCharAI(char symbol)
{
    switch (g_selectedGame)
    {
    case GameChoice::XO:
        return std::make_shared<XOMinimaxPlayer>("Smart AI", symbol);

    case GameChoice::WORD:
        return std::make_shared<WordSmartAI>("Smart AI", symbol);

    case GameChoice::FIVE_BY_FIVE:
        return std::make_shared<FiveByFiveAI>("Smart AI", symbol);

    case GameChoice::DIAMOND:
        return std::make_shared<DiamondSmartPlayer>("Smart AI", symbol);

    case GameChoice::MISERE:
        return std::make_shared<MisereSmartPlayer>("Smart AI", symbol);

    case GameChoice::SUS:
        return std::make_shared<SUSSmartPlayer>("Smart AI", symbol);

    case GameChoice::FOUR_IN_A_ROW:
        return std::make_shared<FourInARowSmartPlayer>("Smart AI", symbol);

    case GameChoice::PYRAMID:
        return std::make_shared<PyramidAIPlayer>("Smart AI", symbol);

    case GameChoice::FOUR_BY_FOUR:
        return std::make_shared<FourxFourAIPlayer>("Smart AI", symbol);

    case GameChoice::MEMORY:
        return std::make_shared<MemoryRandomPlayer>("Random Computer", symbol);

    case GameChoice::INFINITY_GAME:
    default:
        return std::make_shared<bgf::RandomPlayer<char>>(
            "Random Computer", symbol
        );
    }
}


// ==================== Game Name ====================

std::string GetGameName()
{
    switch (g_selectedGame)
    {
    case GameChoice::XO:            return "Classic XO";
    case GameChoice::NUMERICAL:     return "Numerical Tic-Tac-Toe";
    case GameChoice::INFINITY_GAME: return "Infinity Tic-Tac-Toe";
    case GameChoice::MEMORY:        return "Memory Tic-Tac-Toe";
    case GameChoice::WORD:          return "Word Tic-Tac-Toe";
    case GameChoice::FIVE_BY_FIVE:  return "Five By Five Tic-Tac-Toe";
    case GameChoice::DIAMOND:       return "Diamond Game";
    case GameChoice::MISERE:       return "Misere Tic-Tac-Toe";
    case GameChoice::SUS:           return "SUS";
    case GameChoice::FOUR_IN_A_ROW: return "Four in a Row";
    case GameChoice::PYRAMID:       return "Pyramid Tic-Tac-Toe";
    case GameChoice::FOUR_BY_FOUR:  return "Four-by-Four Tic-Tac-Toe";
    }

    return "Board Game";
}


// ==================== Menu ====================

void ShowMenu()
{
    g_charGame.reset();
    g_numGame.reset();

    g_selectedRow = -1;
    g_selectedCol = -1;

    g_gameOverMessageShown = false;

    for (HWND control : g_menuControls)
    {
        if (control)
            ShowWindow(control, SW_SHOW);
    }

    for (HWND control : g_gameControls)
    {
        if (control)
            ShowWindow(control, SW_HIDE);
    }
}

void ShowGame()
{
    for (HWND control : g_menuControls)
    {
        if (control)
            ShowWindow(control, SW_HIDE);
    }

    for (HWND control : g_gameControls)
    {
        if (control)
            ShowWindow(control, SW_SHOW);
    }

    for (HWND button : g_numButtons)
    {
        if (button)
            ShowWindow(button, IsNumerical() ? SW_SHOW : SW_HIDE);
    }
}


// ==================== Computer Turns ====================

void RunComputerTurns()
{
    if (IsNumerical())
    {
        while (
            g_numGame &&
            g_numGame->get_status() == bgf::GameStatus::IN_PROGRESS &&
            g_numGame->get_current_player().get_type() != bgf::PlayerType::HUMAN
        )
        {
            if (!g_numGame->step_ai())
                break;
        }
    }
    else
    {
        while (
            g_charGame &&
            g_charGame->get_status() == bgf::GameStatus::IN_PROGRESS &&
            g_charGame->get_current_player().get_type() != bgf::PlayerType::HUMAN
        )
        {
            if (!g_charGame->step_ai())
                break;
        }
    }
}


// ==================== Update Character Screen ====================

void UpdateCharScreen(HWND hwnd)
{
    if (!g_charGame)
        return;

    const bgf::Board<char>& board = g_charGame->get_board();

    auto matrix = board.get_display_matrix();

    int rows = board.get_rows();
    int cols = board.get_columns();

    bool isOver =
        g_charGame->get_status() != bgf::GameStatus::IN_PROGRESS;

    int cellSize = 105;
    int spacing = 108;

    if (rows == 6 && cols == 7)
    {
        cellSize = 68;
        spacing = 76;
    }
    else if (rows == 5)
    {
        cellSize = 76;
        spacing = 80;
    }
    else if (IsPyramid())
    {
        cellSize = 78;
        spacing = 82;
    }
    else if (IsFourByFour())
    {
        cellSize = 92;
        spacing = 98;
    }

    int boardWidth = cols * spacing;

    int startX = (WINDOW_WIDTH - boardWidth) / 2;
    int startY = (rows == 6) ? 125 : 145;

    char currentSymbol = g_charGame->get_current_player().get_symbol();

    for (int r = 0; r < 6; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            if (!g_cells[r][c])
                continue;

            if (r >= rows || c >= cols)
            {
                ShowWindow(g_cells[r][c], SW_HIDE);
                continue;
            }

            ShowWindow(g_cells[r][c], SW_SHOW);

            MoveWindow(
                g_cells[r][c],
                startX + c * spacing,
                startY + r * spacing,
                cellSize,
                cellSize,
                TRUE
            );

            char value = matrix[r][c];

            // Do not display blocked Pyramid cells.
            char shownValue = (value == '#' || value == ' ') ? ' ' : value;

            char label[2] = { shownValue, '\0' };

            SetWindowTextA(g_cells[r][c], label);

            bool enabled = !isOver && value == ' ';

            if (IsPyramid())
            {
                bool validPosition = false;

                if (r == 0 && c == 2)
                    validPosition = true;

                if (r == 1 && c >= 1 && c <= 3)
                    validPosition = true;

                if (r == 2 && c >= 0 && c <= 4)
                    validPosition = true;

                enabled = enabled && validPosition;
            }

            // Four-by-Four requires selecting a source symbol first,
            // then selecting an empty destination.
            if (IsFourByFour())
            {
                enabled = !isOver &&
                    (value == ' ' || value == currentSymbol);
            }

            EnableWindow(g_cells[r][c], enabled);
        }
    }

    std::string status;

    if (isOver)
    {
        status = g_charGame->get_status_message();
    }
    else
    {
        status = "Turn: " + g_charGame->get_current_player().get_name();

        if (IsWordGame())
        {
            if (g_selectedRow == -1)
                status += " - Select a cell, then type a letter";
            else
                status += " - Type a letter";
        }

        if (IsFourByFour())
        {
            if (g_selectedRow == -1)
                status += " - Select your symbol to move";
            else
                status += " - Select an adjacent empty cell";
        }
    }

    SetWindowTextA(g_statusText, status.c_str());

    if (isOver && !g_gameOverMessageShown)
    {
        g_gameOverMessageShown = true;

        MessageBoxA(
            hwnd,
            status.c_str(),
            "Game Over",
            MB_OK | MB_ICONINFORMATION
        );
    }
}


// ==================== Update Numerical Screen ====================

void UpdateNumericalScreen(HWND hwnd)
{
    if (!g_numGame)
        return;

    const bgf::Board<int>& board = g_numGame->get_board();

    auto matrix = board.get_display_matrix();

    bool isOver =
        g_numGame->get_status() != bgf::GameStatus::IN_PROGRESS;

    int startX = (WINDOW_WIDTH - 3 * 108) / 2;
    int startY = 145;

    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 3; ++c)
        {
            MoveWindow(
                g_cells[r][c],
                startX + c * 108,
                startY + r * 108,
                105,
                105,
                TRUE
            );

            ShowWindow(g_cells[r][c], SW_SHOW);

            std::string label =
                matrix[r][c] == 0 ? " " : std::to_string(matrix[r][c]);

            SetWindowTextA(g_cells[r][c], label.c_str());

            bool enabled = !isOver && matrix[r][c] == 0;

            EnableWindow(g_cells[r][c], enabled);
        }
    }

    for (int r = 0; r < 6; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            if (r >= 3 || c >= 3)
                ShowWindow(g_cells[r][c], SW_HIDE);
        }
    }

    std::string status;

    if (isOver)
    {
        status = g_numGame->get_status_message();
    }
    else
    {
        status = "Turn: " + g_numGame->get_current_player().get_name();

        status += (g_selectedRow == -1)
            ? " - Select an empty cell"
            : " - Select an available number";
    }

    SetWindowTextA(g_statusText, status.c_str());

    int symbol = g_numGame->get_current_player().get_symbol();

    auto validMoves = board.get_valid_moves(symbol);

    for (int number = 1; number <= 9; ++number)
    {
        bool enabled = false;

        if (!isOver && g_selectedRow != -1)
        {
            for (const auto& move : validMoves)
            {
                if (
                    move.get_x() == g_selectedRow &&
                    move.get_y() == g_selectedCol &&
                    move.get_symbol() == number
                )
                {
                    enabled = true;
                    break;
                }
            }
        }

        EnableWindow(g_numButtons[number - 1], enabled);
    }

    if (isOver && !g_gameOverMessageShown)
    {
        g_gameOverMessageShown = true;

        MessageBoxA(
            hwnd,
            status.c_str(),
            "Game Over",
            MB_OK | MB_ICONINFORMATION
        );
    }
}


void UpdateCurrentScreen(HWND hwnd)
{
    if (IsNumerical())
        UpdateNumericalScreen(hwnd);
    else
        UpdateCharScreen(hwnd);
}


// ==================== Start Selected Game ====================

void StartSelectedGame(HWND hwnd, bool vsAI, bool vsComputer = false)
{
    g_charGame.reset();
    g_numGame.reset();

    g_selectedRow = -1;
    g_selectedCol = -1;

    g_gameOverMessageShown = false;

    if (IsNumerical())
    {
        auto board = std::make_shared<NumericalTicTacToeBoard>();

        std::shared_ptr<bgf::Player<int>> p1;
        std::shared_ptr<bgf::Player<int>> p2;

        if (vsComputer)
        {
            p1 = std::make_shared<bgf::RandomPlayer<int>>(
                "Computer 1", 1
            );

            p2 = std::make_shared<bgf::RandomPlayer<int>>(
                "Computer 2", 2
            );
        }
        else
        {
            p1 = std::make_shared<bgf::Player<int>>(
                "Player 1", 1, bgf::PlayerType::HUMAN
            );

            if (vsAI)
            {
                p2 = std::make_shared<bgf::RandomPlayer<int>>(
                    "Random Computer", 2
                );
            }
            else
            {
                p2 = std::make_shared<bgf::Player<int>>(
                    "Player 2", 2, bgf::PlayerType::HUMAN
                );
            }
        }

        g_numGame = std::make_unique<bgf::GameEngine<int>>(
            board,
            std::array<std::shared_ptr<bgf::Player<int>>, 2>{p1, p2},
            nullptr
        );
    }
    else
    {
        auto board = CreateCharBoard();

        if (!board)
            return;

        std::shared_ptr<bgf::Player<char>> p1;
        std::shared_ptr<bgf::Player<char>> p2;

        const bool isSUS =
            (g_selectedGame == GameChoice::SUS);

        const char symbol1 = isSUS ? 'S' : 'X';
        const char symbol2 = isSUS ? 'U' : 'O';

        if (vsComputer)
        {
            p1 = CreateCharAI(symbol1);
            p2 = CreateCharAI(symbol2);
        }
        else
        {
            p1 = std::make_shared<bgf::Player<char>>(
                isSUS ? "Player S" : "Player X",
                symbol1,
                bgf::PlayerType::HUMAN
            );

            if (vsAI)
            {
                p2 = CreateCharAI(symbol2);
            }
            else
            {
                p2 = std::make_shared<bgf::Player<char>>(
                    isSUS ? "Player U" : "Player O",
                    symbol2,
                    bgf::PlayerType::HUMAN
                );
            }
        }

        g_charGame = std::make_unique<bgf::GameEngine<char>>(
            board,
            std::array<std::shared_ptr<bgf::Player<char>>, 2>{p1, p2},
            nullptr
        );
    }

    ShowGame();

    RunComputerTurns();

    UpdateCurrentScreen(hwnd);
}


// ==================== Button Drawing ====================

COLORREF ButtonColor(int id)
{
    if (id == ID_EXIT)
        return EXIT_COLOR;

    if (id >= ID_CELL_START && id < ID_CELL_START + 42)
        return CELL_COLOR;

    return BUTTON_COLOR;
}


void PaintButton(const DRAWITEMSTRUCT* item)
{
    const int id = static_cast<int>(item->CtlID);

    HBRUSH brush = CreateSolidBrush(ButtonColor(id));

    FillRect(item->hDC, &item->rcItem, brush);

    DeleteObject(brush);

    SetBkMode(item->hDC, TRANSPARENT);
    SetTextColor(item->hDC, TEXT_COLOR);

    HFONT font =
        (id >= ID_CELL_START && id < ID_CELL_START + 42)
        ? g_cellFont
        : g_smallFont;

    if (font)
        SelectObject(item->hDC, font);

    char label[128] = {};

    GetWindowTextA(item->hwndItem, label, sizeof(label));

    DrawTextA(
        item->hDC,
        label,
        -1,
        const_cast<RECT*>(&item->rcItem),
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    if (item->itemState & ODS_FOCUS)
        DrawFocusRect(item->hDC, &item->rcItem);
}


// ==================== Window Procedure ====================

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
    case WM_ERASEBKGND:
    {
        RECT area;

        GetClientRect(hwnd, &area);

        FillRect(
            reinterpret_cast<HDC>(wParam),
            &area,
            g_backgroundBrush
        );

        return 1;
    }

    case WM_CTLCOLORSTATIC:
    {
        HDC dc = reinterpret_cast<HDC>(wParam);

        SetTextColor(dc, TEXT_COLOR);
        SetBkMode(dc, TRANSPARENT);

        return reinterpret_cast<LRESULT>(g_backgroundBrush);
    }

    case WM_DRAWITEM:
        PaintButton(reinterpret_cast<DRAWITEMSTRUCT*>(lParam));
        return TRUE;


    // ==================== Create Window Controls ====================

    case WM_CREATE:
    {
        g_backgroundBrush = CreateSolidBrush(BG_COLOR);

        g_menuControls[0] = CreateWindowA(
            "STATIC",
            "BOARD GAMES",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            150, 25, 440, 45,
            hwnd,
            nullptr,
            nullptr,
            nullptr
        );

        const char* gameNames[12] =
        {
            "Classic XO",
            "Numerical Tic-Tac-Toe",
            "Infinity Tic-Tac-Toe",
            "Memory Tic-Tac-Toe",
            "Word Tic-Tac-Toe",
            "Five By Five Tic-Tac-Toe",
            "Diamond Game",
            "Misere Tic-Tac-Toe",
            "SUS",
            "Four in a Row",
            "Pyramid Tic-Tac-Toe",
            "Four-by-Four Tic-Tac-Toe"
        };

        for (int i = 0; i < 12; ++i)
        {
            int column = i / 6;
            int row = i % 6;

            int x = (column == 0) ? 65 : 375;
            int y = 105 + row * 75;

            g_menuControls[i + 1] = CreateWindowA(
                "BUTTON",
                gameNames[i],
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                x, y, 290, 48,
                hwnd,
                (HMENU)(INT_PTR)(ID_GAME_XO + i),
                nullptr,
                nullptr
            );
        }

        g_menuControls[13] = CreateWindowA(
            "BUTTON",
            "Exit",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            220, 590, 300, 45,
            hwnd,
            (HMENU)(INT_PTR)ID_EXIT,
            nullptr,
            nullptr
        );


        HWND btnAI = CreateWindowA(
            "BUTTON",
            "New: Human vs Computer",
            WS_CHILD | BS_OWNERDRAW,
            25, 15, 210, 35,
            hwnd,
            (HMENU)(INT_PTR)ID_AI,
            nullptr,
            nullptr
        );

        HWND btnHumans = CreateWindowA(
            "BUTTON",
            "New: 2 Players",
            WS_CHILD | BS_OWNERDRAW,
            245, 15, 170, 35,
            hwnd,
            (HMENU)(INT_PTR)ID_HUMANS,
            nullptr,
            nullptr
        );

        HWND btnComputers = CreateWindowA(
            "BUTTON",
            "New: Computer vs Computer",
            WS_CHILD | BS_OWNERDRAW,
            425, 15, 280, 35,
            hwnd,
            (HMENU)(INT_PTR)ID_COMPUTERS,
            nullptr,
            nullptr
        );

        g_statusText = CreateWindowA(
            "STATIC",
            "Game status",
            WS_CHILD | SS_CENTER,
            25, 65, 680, 30,
            hwnd,
            nullptr,
            nullptr,
            nullptr
        );


        // Create board cells (maximum 6 x 7).

        for (int r = 0; r < 6; ++r)
        {
            for (int c = 0; c < 7; ++c)
            {
                int id = ID_CELL_START + r * 7 + c;

                g_cells[r][c] = CreateWindowA(
                    "BUTTON",
                    " ",
                    WS_CHILD | BS_OWNERDRAW,
                    0, 0, 70, 70,
                    hwnd,
                    (HMENU)(INT_PTR)id,
                    nullptr,
                    nullptr
                );
            }
        }


        // Numerical buttons.

        for (int i = 0; i < 9; ++i)
        {
            std::string label = std::to_string(i + 1);

            g_numButtons[i] = CreateWindowA(
                "BUTTON",
                label.c_str(),
                WS_CHILD | BS_OWNERDRAW,
                85 + i * 65, 590, 55, 42,
                hwnd,
                (HMENU)(INT_PTR)(ID_NUM_START + i),
                nullptr,
                nullptr
            );
        }


        HWND btnBack = CreateWindowA(
            "BUTTON",
            "Back to Menu",
            WS_CHILD | BS_OWNERDRAW,
            285, 660, 170, 38,
            hwnd,
            (HMENU)(INT_PTR)ID_BACK,
            nullptr,
            nullptr
        );


        // Fonts.

        g_titleFont = CreateFontA(
            30, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );

        g_cellFont = CreateFontA(
            34, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );

        g_smallFont = CreateFontA(
            18, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        SendMessageA(
            g_menuControls[0],
            WM_SETFONT,
            (WPARAM)g_titleFont,
            TRUE
        );

        SendMessageA(
            g_statusText,
            WM_SETFONT,
            (WPARAM)g_smallFont,
            TRUE
        );

        for (HWND control : g_menuControls)
        {
            if (control && control != g_menuControls[0])
            {
                SendMessageA(
                    control,
                    WM_SETFONT,
                    (WPARAM)g_smallFont,
                    TRUE
                );
            }
        }

        SendMessageA(btnAI, WM_SETFONT, (WPARAM)g_smallFont, TRUE);
        SendMessageA(btnHumans, WM_SETFONT, (WPARAM)g_smallFont, TRUE);
        SendMessageA(btnComputers, WM_SETFONT, (WPARAM)g_smallFont, TRUE);
        SendMessageA(btnBack, WM_SETFONT, (WPARAM)g_smallFont, TRUE);

        for (auto& row : g_cells)
        {
            for (HWND cell : row)
            {
                if (cell)
                    SendMessageA(cell, WM_SETFONT, (WPARAM)g_cellFont, TRUE);
            }
        }

        for (HWND button : g_numButtons)
        {
            if (button)
                SendMessageA(button, WM_SETFONT, (WPARAM)g_smallFont, TRUE);
        }


        // Game controls list.

        g_gameControls[0] = btnAI;
        g_gameControls[1] = btnHumans;
        g_gameControls[2] = g_statusText;

        for (int r = 0; r < 6; ++r)
        {
            for (int c = 0; c < 7; ++c)
            {
                g_gameControls[3 + r * 7 + c] = g_cells[r][c];
            }
        }

        for (int i = 0; i < 9; ++i)
        {
            g_gameControls[45 + i] = g_numButtons[i];
        }

        g_gameControls[54] = btnBack;
        g_gameControls[55] = btnComputers;

        ShowMenu();

        return 0;
    }


    // ==================== Commands ====================

    case WM_COMMAND:
    {
        int id = LOWORD(wParam);

        // Select a game.
        if (id >= ID_GAME_XO && id <= ID_GAME_FOUR_BY_FOUR)
        {
            switch (id)
            {
            case ID_GAME_XO:
                g_selectedGame = GameChoice::XO;
                break;

            case ID_GAME_NUMERICAL:
                g_selectedGame = GameChoice::NUMERICAL;
                break;

            case ID_GAME_INFINITY:
                g_selectedGame = GameChoice::INFINITY_GAME;
                break;

            case ID_GAME_MEMORY:
                g_selectedGame = GameChoice::MEMORY;
                break;

            case ID_GAME_WORD:
                g_selectedGame = GameChoice::WORD;
                break;

            case ID_GAME_FIVE:
                g_selectedGame = GameChoice::FIVE_BY_FIVE;
                break;

            case ID_GAME_DIAMOND:
                g_selectedGame = GameChoice::DIAMOND;
                break;

            case ID_GAME_MISERE:
                g_selectedGame = GameChoice::MISERE;
                break;

            case ID_GAME_SUS:
                g_selectedGame = GameChoice::SUS;
                break;

            case ID_GAME_FOUR_IN_ROW:
                g_selectedGame = GameChoice::FOUR_IN_A_ROW;
                break;

            case ID_GAME_PYRAMID:
                g_selectedGame = GameChoice::PYRAMID;
                break;

            case ID_GAME_FOUR_BY_FOUR:
                g_selectedGame = GameChoice::FOUR_BY_FOUR;
                break;
            }

            StartSelectedGame(hwnd, true);

            return 0;
        }


        if (id == ID_EXIT)
        {
            DestroyWindow(hwnd);
            return 0;
        }

        if (id == ID_BACK)
        {
            ShowMenu();
            return 0;
        }

        if (id == ID_AI)
        {
            StartSelectedGame(hwnd, true);
            return 0;
        }

        if (id == ID_HUMANS)
        {
            StartSelectedGame(hwnd, false);
            return 0;
        }

        if (id == ID_COMPUTERS)
        {
            StartSelectedGame(hwnd, false, true);
            return 0;
        }


        // ==================== Board Cell Click ====================

        if (id >= ID_CELL_START && id < ID_CELL_START + 42)
        {
            int index = id - ID_CELL_START;

            int row = index / 7;
            int col = index % 7;

            if (IsNumerical())
            {
                if (!g_numGame || row >= 3 || col >= 3)
                    return 0;

                auto matrix =
                    g_numGame->get_board().get_display_matrix();

                if (matrix[row][col] != 0)
                    return 0;

                g_selectedRow = row;
                g_selectedCol = col;

                UpdateNumericalScreen(hwnd);

                return 0;
            }


            if (!g_charGame)
                return 0;


            // Word game: select a cell before typing a letter.

            if (IsWordGame())
            {
                auto matrix =
                    g_charGame->get_board().get_display_matrix();

                if (
                    row >= (int)matrix.size() ||
                    col >= (int)matrix[0].size() ||
                    matrix[row][col] != ' '
                )
                {
                    return 0;
                }

                g_selectedRow = row;
                g_selectedCol = col;

                SetFocus(hwnd);

                SetWindowTextA(
                    g_statusText,
                    "Select a cell, then type one English letter on your keyboard."
                );

                return 0;
            }


            // Four-by-Four:
            // First click selects the source symbol.
            // Second click selects the destination.

            if (IsFourByFour())
            {
                auto matrix =
                    g_charGame->get_board().get_display_matrix();

                if (row >= (int)matrix.size() ||
                    col >= (int)matrix[0].size())
                {
                    return 0;
                }

                char symbol =
                    g_charGame->get_current_player().get_symbol();

                char clickedValue = matrix[row][col];

                // First selection.
                if (g_selectedRow == -1)
                {
                    if (clickedValue != symbol)
                    {
                        MessageBeep(MB_ICONWARNING);
                        return 0;
                    }

                    g_selectedRow = row;
                    g_selectedCol = col;

                    UpdateCharScreen(hwnd);

                    return 0;
                }

                // Clicking the selected source again cancels selection.
                if (row == g_selectedRow && col == g_selectedCol)
                {
                    g_selectedRow = -1;
                    g_selectedCol = -1;

                    UpdateCharScreen(hwnd);

                    return 0;
                }

                // Clicking another own symbol changes the source.
                if (clickedValue == symbol)
                {
                    g_selectedRow = row;
                    g_selectedCol = col;

                    UpdateCharScreen(hwnd);

                    return 0;
                }

                // Try moving to the selected destination.
                bool moved = g_charGame->submit_move(
                    bgf::Move<char>(
                        row,
                        col,
                        symbol,
                        g_selectedRow,
                        g_selectedCol
                    )
                );

                if (moved)
                {
                    g_selectedRow = -1;
                    g_selectedCol = -1;

                    RunComputerTurns();

                    UpdateCharScreen(hwnd);
                }
                else
                {
                    MessageBeep(MB_ICONWARNING);
                }

                return 0;
            }


            // Other character games.

            char symbol =
                g_charGame->get_current_player().get_symbol();

            bool moved = g_charGame->submit_move(
                bgf::Move<char>(row, col, symbol)
            );

            if (moved)
            {
                g_selectedRow = -1;
                g_selectedCol = -1;

                RunComputerTurns();

                UpdateCharScreen(hwnd);
            }
            else
            {
                MessageBeep(MB_ICONWARNING);
            }

            return 0;
        }


        // ==================== Numerical Number Buttons ====================

        if (id >= ID_NUM_START && id < ID_NUM_START + 9)
        {
            if (!g_numGame || g_selectedRow == -1)
                return 0;

            int number = id - ID_NUM_START + 1;

            bool moved = g_numGame->submit_move(
                bgf::Move<int>(
                    g_selectedRow,
                    g_selectedCol,
                    number
                )
            );

            if (moved)
            {
                g_selectedRow = -1;
                g_selectedCol = -1;

                RunComputerTurns();
            }
            else
            {
                MessageBeep(MB_ICONWARNING);
            }

            UpdateNumericalScreen(hwnd);

            return 0;
        }

        return 0;
    }


    // ==================== Keyboard Input ====================

    case WM_CHAR:
    {
        if (
            IsWordGame() &&
            g_charGame &&
            g_selectedRow != -1 &&
            g_charGame->get_status() == bgf::GameStatus::IN_PROGRESS
        )
        {
            if (std::isalpha(static_cast<unsigned char>(wParam)))
            {
                char letter = static_cast<char>(
                    std::toupper(static_cast<unsigned char>(wParam))
                );

                bool moved = g_charGame->submit_move(
                    bgf::Move<char>(
                        g_selectedRow,
                        g_selectedCol,
                        letter
                    )
                );

                if (moved)
                {
                    g_selectedRow = -1;
                    g_selectedCol = -1;

                    RunComputerTurns();

                    UpdateCharScreen(hwnd);
                }
                else
                {
                    SetWindowTextA(
                        g_statusText,
                        "Invalid letter or move. Select a cell and try again."
                    );
                }
            }

            return 0;
        }

        break;
    }


    // ==================== Destroy Window ====================

    case WM_DESTROY:
    {
        g_charGame.reset();
        g_numGame.reset();

        if (g_titleFont)
            DeleteObject(g_titleFont);

        if (g_cellFont)
            DeleteObject(g_cellFont);

        if (g_smallFont)
            DeleteObject(g_smallFont);

        if (g_backgroundBrush)
            DeleteObject(g_backgroundBrush);

        PostQuitMessage(0);

        return 0;
    }
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}


// ==================== WinMain ====================

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow)
{
    WNDCLASSA wc = {};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "BoardGamesWindow";
    wc.hbrBackground = nullptr;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    if (!RegisterClassA(&wc))
        return 0;

    HWND hwnd = CreateWindowA(
        "BoardGamesWindow",
        "Board Games - All Games",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwnd)
        return 0;

    ShowWindow(hwnd, nCmdShow);

    UpdateWindow(hwnd);

    MSG msg = {};

    while (GetMessageA(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}
