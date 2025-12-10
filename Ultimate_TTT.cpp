/**
 * @file Ultimate_TTT.cpp
 * @brief Implementation of the Ultimate Tic-Tac-Toe game logic and UI.
 * @details This implementation features a "Free Move" variant where players are not
 * strictly constrained to a specific mini-board based on the previous move,
 * unless the target mini-board is closed.
 */

#include "Ultimate_TTT.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <ctime>

using namespace std;

// ================= COLORS =================
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define YELLOW  "\033[33m"
#define GREEN   "\033[32m"
#define GRAY    "\033[90m"

// ================= ULTIMATE BOARD IMPLEMENTATION =================

/**
 * @brief Constructs the Ultimate Tic-Tac-Toe board.
 * @details Initializes a 9x9 grid with empty spaces and resets the status of
 * all 9 mini-boards. Seeds the random number generator.
 */
Ultimate_Board::Ultimate_Board() : Board<char>(9, 9) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            board[i][j] = ' ';

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            mini_board_status[i][j] = ' '; // ' ' = active, 'D' = draw, 'X'/'O' = won

    // Note: In the simplified "Free-Move" variant we do NOT enforce next-active constraints.
    next_active_row = -1;
    next_active_col = -1;
    srand(static_cast<unsigned int>(time(nullptr)));
}

/**
 * @brief Validates a move according to the game rules.
 * @param x The row index (0-8).
 * @param y The column index (0-8).
 * @return int Error code:
 * 0 - Valid move.
 * 1 - Out of bounds.
 * 2 - Cell already occupied.
 * 4 - Target mini-board is closed (won or full).
 * @note This variant does NOT check for Error 3 (Wrong Mini-Board constraint).
 */
int Ultimate_Board::validate_move(int x, int y) {
    if (x < 0 || x >= 9 || y < 0 || y >= 9) return 1; // out of bounds
    if (board[x][y] != ' ') return 2; // occupied

    int mini_r = x / 3, mini_c = y / 3;

    // Simplified rules: only forbid playing inside a closed mini-board
    if (mini_board_status[mini_r][mini_c] != ' ') return 4; // mini-board closed

    return 0; // valid
}

/**
 * @brief Updates the board state after a valid move.
 * @details Places the symbol, checks if the local mini-board is won, and if so,
 * visually overwrites the mini-board with the winner's symbol.
 * @param move Pointer to the Move object containing coordinates and symbol.
 * @return true if the move was successfully applied, false if invalid.
 */
bool Ultimate_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();

    if (validate_move(x, y) != 0) return false;

    board[x][y] = move->get_symbol();
    n_moves++;

    int mini_r = x / 3;
    int mini_c = y / 3;

    // Update mini-board status if it was active
    if (mini_board_status[mini_r][mini_c] == ' ') {
        char win = check_mini_board_win(mini_r, mini_c);
        if (win != ' ') {
            mini_board_status[mini_r][mini_c] = win;

            // Visual Effect: Fill the entire mini-board with the winner's symbol
            for (int i = mini_r * 3; i < mini_r * 3 + 3; i++) {
                for (int j = mini_c * 3; j < mini_c * 3 + 3; j++) {
                    board[i][j] = win;
                }
            }
        }
        else {
            // Check for Draw (Full Mini-Board)
            bool full = true;
            for (int i = mini_r * 3; i < mini_r * 3 + 3; i++)
                for (int j = mini_c * 3; j < mini_c * 3 + 3; j++)
                    if (board[i][j] == ' ') full = false;

            if (full) mini_board_status[mini_r][mini_c] = 'D';
        }
    }

    // NOTE: In Free-Move variant, DO NOT set any next_active_row/col constraints.
    next_active_row = -1;
    next_active_col = -1;

    return true;
}

/**
 * @brief Checks if a specific 3x3 mini-board has been won.
 * @param r Row index of the mini-board (0-2).
 * @param c Column index of the mini-board (0-2).
 * @return char The symbol of the winner ('X' or 'O'), or ' ' if no winner.
 */
char Ultimate_Board::check_mini_board_win(int r, int c) {
    int sr = r * 3, sc = c * 3;

    // Rows & Cols
    for (int i = 0; i < 3; i++) {
        char s = board[sr + i][sc];
        if (s != ' ' && s == board[sr + i][sc + 1] && s == board[sr + i][sc + 2]) return s;

        s = board[sr][sc + i];
        if (s != ' ' && s == board[sr + 1][sc + i] && s == board[sr + 2][sc + i]) return s;
    }

    // Diagonals
    char s = board[sr][sc];
    if (s != ' ' && s == board[sr + 1][sc + 1] && s == board[sr + 2][sc + 2]) return s;

    s = board[sr][sc + 2];
    if (s != ' ' && s == board[sr + 1][sc + 1] && s == board[sr + 2][sc]) return s;

    return ' '; // no winner
}

/**
 * @brief Determines the overall winner of the game.
 * @details Checks the status of the 9 mini-boards to see if they form a winning line.
 * @return char The symbol of the overall winner, or ' ' if none.
 */
char Ultimate_Board::get_winner_symbol() {
    // Check global board rows/cols
    for (int i = 0; i < 3; i++) {
        if (mini_board_status[i][0] != ' ' && mini_board_status[i][0] != 'D' &&
            mini_board_status[i][0] == mini_board_status[i][1] &&
            mini_board_status[i][0] == mini_board_status[i][2]) return mini_board_status[i][0];

        if (mini_board_status[0][i] != ' ' && mini_board_status[0][i] != 'D' &&
            mini_board_status[0][i] == mini_board_status[1][i] &&
            mini_board_status[0][i] == mini_board_status[2][i]) return mini_board_status[0][i];
    }

    // Check global board diagonals
    if (mini_board_status[0][0] != ' ' && mini_board_status[0][0] != 'D' &&
        mini_board_status[0][0] == mini_board_status[1][1] &&
        mini_board_status[0][0] == mini_board_status[2][2]) return mini_board_status[0][0];

    if (mini_board_status[0][2] != ' ' && mini_board_status[0][2] != 'D' &&
        mini_board_status[0][2] == mini_board_status[1][1] &&
        mini_board_status[0][2] == mini_board_status[2][0]) return mini_board_status[0][2];

    return ' ';
}

/**
 * @brief Checks if the specified player has won.
 */
bool Ultimate_Board::is_win(Player<char>* p) { return get_winner_symbol() == p->get_symbol(); }

/**
 * @brief Checks if the specified player has lost.
 */
bool Ultimate_Board::is_lose(Player<char>* p) {
    char winner = get_winner_symbol();
    return winner != ' ' && winner != p->get_symbol();
}

/**
 * @brief Checks if the game is a draw.
 * @details A draw occurs if no one won and all mini-boards are either won or drawn (full).
 */
bool Ultimate_Board::is_draw(Player<char>*) {
    if (get_winner_symbol() != ' ') return false;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (mini_board_status[i][j] == ' ') return false;
    return true;
}

/**
 * @brief Checks if the game is over (Win, Loss, or Draw).
 */
bool Ultimate_Board::game_is_over(Player<char>* p) { return is_win(p) || is_lose(p) || is_draw(p); }

// ================== ULTIMATE UI IMPLEMENTATION ==================

/**
 * @brief Standard display function required by the base UI class.
 * @details Displays the raw 9x9 matrix. This is a fallback if the custom print isn't used.
 * @param matrix The 2D vector representing the board.
 */
void Ultimate_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n    " << GRAY << "  0   1   2   3   4   5   6   7   8" << RESET << "\n";
    cout << "    " << GRAY << string(37, '-') << RESET << "\n";
    for (int i = 0; i < 9; i++) {
        cout << GRAY << i << "   | " << RESET;
        for (int j = 0; j < 9; j++) {
            char c = matrix[i][j];
            string color = (c == 'X' ? RED : (c == 'O' ? BLUE : RESET));
            cout << color << (c == ' ' ? '.' : c) << RESET;
            if ((j + 1) % 3 == 0) cout << GRAY << " | " << RESET;
            else cout << "   ";
        }
        cout << "\n";
        if ((i + 1) % 3 == 0) cout << "    " << GRAY << string(37, '-') << RESET << "\n";
        else cout << "\n";
    }
}

/**
 * @brief Custom display function that visualizes the status of Mini-Boards.
 * @details Colors the entire mini-board Red/Blue if it is won by X/O.
 * @param u_board Reference to the Ultimate_Board object.
 */
void Ultimate_UI::print_ultimate_board(Ultimate_Board& u_board) {
    cout << "\n    " << GRAY << "  0   1   2   3   4   5   6   7   8" << RESET << "\n";
    cout << "    " << GRAY << string(37, '-') << RESET << "\n";

    for (int i = 0; i < 9; i++) {
        cout << GRAY << i << "   | " << RESET;
        for (int j = 0; j < 9; j++) {
            int mini_r = i / 3;
            int mini_c = j / 3;
            char status = u_board.get_mini_board_status(mini_r, mini_c);

            string color = RESET;
            if (status == 'X') color = RED;
            else if (status == 'O') color = BLUE;
            else if (status == 'D') color = GREEN;

            char cell_val = u_board.get_cell(i, j);
            string cell_color = color;

            if (status == ' ') {
                if (cell_val == 'X') cell_color = RED;
                else if (cell_val == 'O') cell_color = BLUE;
                else cell_color = RESET;
            }

            cout << cell_color << (cell_val == ' ' ? '.' : cell_val) << RESET;

            if ((j + 1) % 3 == 0) cout << GRAY << " | " << RESET;
            else cout << "   ";
        }
        cout << "\n";
        if ((i + 1) % 3 == 0) cout << "    " << GRAY << string(37, '-') << RESET << "\n";
        else cout << "\n";
    }

    // In the simplified Free-Move variant we don't show next-active board; just inform the players.
    cout << YELLOW << "Mode: Free Move — play in any available cell inside any active mini-board." << RESET << "\n";
}

/**
 * @brief Factory method to create a new player.
 * @param name Name of the player.
 * @param symbol Symbol of the player ('X' or 'O').
 * @param type Type of player (HUMAN or COMPUTER).
 * @return Player<char>* Pointer to the created player object.
 */
Player<char>* Ultimate_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Gets a move from the player.
 * @details Handles input for both Human and Computer. Since this is the "Free Move"
 * variant, the Computer picks randomly, and the Human can choose any open cell.
 * @param player Pointer to the current Player object.
 * @return Move<char>* Pointer to the selected move.
 */
Move<char>* Ultimate_UI::get_move(Player<char>* player) {
    Ultimate_Board* u_board = dynamic_cast<Ultimate_Board*>(player->get_board_ptr());

    // NOTE: Board printing removed here to avoid duplication if GameManager handles it.
    // u_board->print_ultimate_board(*u_board); 

    // ========= COMPUTER =========
    if (player->get_type() == PlayerType::COMPUTER) {
        int x, y;
        do {
            x = rand() % 9;
            y = rand() % 9;
        } while (u_board->validate_move(x, y) != 0);

        cout << GREEN << player->get_name()
            << " plays (" << x << ", " << y << ")\n"
            << RESET;

        return new Move<char>(x, y, player->get_symbol());
    }

    // ========= HUMAN =========
    int x, y;
    while (true) {
        string p_color = (player->get_symbol() == 'X') ? RED : BLUE;

        // Inform player (simple)
        cout << YELLOW << "Free Move: choose any available cell in any active mini-board.\n" << RESET;

        cout << p_color << player->get_name()
            << " (" << player->get_symbol() << ")" << RESET
            << " enter row and column (0-8): ";

        if (cin >> x >> y) {
            int status = u_board->validate_move(x, y);
            if (status == 0)
                return new Move<char>(x, y, player->get_symbol());

            if (status == 1) cout << RED << "Error: Out of bounds!\n" << RESET;
            else if (status == 2) cout << RED << "Error: Cell occupied!\n" << RESET;
            else if (status == 4) cout << RED << "Error: That mini-board is closed!\n" << RESET;
            else cout << RED << "Error: Invalid move!\n" << RESET;
        }
        else {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << RED << "Invalid input format.\n" << RESET;
        }
    }
}

/**
 * @brief Main function to launch the Ultimate Tic-Tac-Toe game.
 * @details Sets up the UI, Board, Players, and GameManager, then starts the game loop.
 */
void playUltimateTTT() {
    Ultimate_UI* ui = new Ultimate_UI();
    Ultimate_Board* board = new Ultimate_Board();

    // Note: 'setup_players' is inherited from generic UI
    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();

    delete board; delete ui; delete players[0]; delete players[1]; delete[] players;
}