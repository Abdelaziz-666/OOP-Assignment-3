/**
 * @mainpage Pyramid Tic-Tac-Toe Documentation
 *
 * @section intro_sec Introduction
 * This is a console-based implementation of a Tic-Tac-Toe game played on a pyramid-shaped board.
 * It supports Human vs Human and Human vs Computer modes, using a Minimax algorithm for the AI.
 *
 * @section features_sec Features
 * - **Pyramid Board**: A unique 3-row board structure.
 * - **Smart AI**: Unbeatable AI using the Minimax algorithm.
 * - **Clean UI**: Colorful console interface using ANSI codes.
 *
 * @section structure_sec Code Structure
 * The project consists of the following main components:
 * - @ref PyramidTTT_Board : Manages the game logic and board state.
 * - @ref PyramidTTT_UI : Handles user input and visual output.
 * - @ref solve_game : The core recursive function for the AI logic.
 */

/**
 * @file PyramidTTT.cpp
 * @brief Implementation of the Pyramid Tic-Tac-Toe game logic and UI.
 *
 * This file contains the mechanics for a 3-row pyramid-shaped Tic-Tac-Toe board,
 * including a Minimax AI solver, board validation, and console-based UI.
 *
 */

#include "PyramidTTT.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>

using namespace std;

// ==================== AI & Helper Functions ====================

/**
 * @brief Checks if a specific symbol has formed a winning pattern.
 *
 * Checks all winning combinations specific to the pyramid geometry:
 * - 1 Horizontal line in Row 1.
 * - 4 Horizontal lines in Row 2 (checking segments of 3).
 * - 1 Vertical line (center column).
 * - 2 Diagonal lines.
 *
 * @param board The 3x5 2D vector representing the game board.
 * @param s The symbol to check for ('X' or 'O').
 * @return true If the symbol 's' has a winning configuration.
 * @return false If no winning configuration is found.
 */
bool check_win_fast(const vector<vector<char>>& board, char s) {
    // Horizontal wins
    // Row 1 (indices 1,2,3)
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;
    // Row 2 (various segments of length 3)
    if (board[2][0] == s && board[2][1] == s && board[2][2] == s) return true;
    if (board[2][1] == s && board[2][2] == s && board[2][3] == s) return true;
    if (board[2][2] == s && board[2][3] == s && board[2][4] == s) return true;

    // Vertical win (The central column: 0,2 -> 1,2 -> 2,2)
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;

    // Diagonal wins
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;

    return false;
}

/**
 * @brief Minimax recursive solver to determine the best move score.
 *
 * This function explores the game tree to find the optimal move.
 * It uses a heuristic score:
 * - Win for AI: +10 points (plus bonus for faster wins).
 * - Win for Human: -10 points (minus penalty for faster losses).
 * - Draw: 0 points.
 *
 * @param board The current state of the board.
 * @param moves_played The count of moves played so far (depth of game).
 * @param ai_symbol The symbol assigned to the AI player.
 * @param human_symbol The symbol assigned to the Human player.
 * @param is_maximizing Boolean flag; true if it's the AI's turn (maximize score), false for Human (minimize score).
 * @return int The calculated score of the board state from the AI's perspective.
 */
int solve_game(vector<vector<char>>& board, int moves_played,
    char ai_symbol, char human_symbol,
    bool is_maximizing)
{
    // Base Case: AI wins
    if (check_win_fast(board, ai_symbol))
        return 10 + (9 - moves_played); // Prefer winning sooner

    // Base Case: Human wins
    if (check_win_fast(board, human_symbol))
        return -10 - (9 - moves_played); // Prefer losing later (if inevitable)

    // Base Case: Draw (Board full)
    if (moves_played >= 9)
        return 0;

    int best_score = is_maximizing ? -1000 : 1000;

    // Optimization: Check center cells first to increase pruning efficiency.
    // Order: Center(1,2), Top(0,2), Bottom-Center(2,2), then others.
    int move_order[9][2] = {
        {1,2},{0,2},{2,2},
        {1,1},{1,3},
        {2,1},{2,3},
        {2,0},{2,4}
    };

    for (auto& mv : move_order) {
        int r = mv[0], c = mv[1];

        // Check if cell is empty
        if (board[r][c] == ' ' || board[r][c] == 0) {
            // Make move
            board[r][c] = is_maximizing ? ai_symbol : human_symbol;

            // Recursive call
            int score = solve_game(board, moves_played + 1,
                ai_symbol, human_symbol,
                !is_maximizing);

            // Undo move (Backtracking)
            board[r][c] = ' ';

            if (is_maximizing)
                best_score = max(best_score, score);
            else
                best_score = min(best_score, score);
        }
    }

    return best_score;
}

// ==================== PyramidTTT_Board Class ====================

/**
 * @brief Constructs an empty Pyramid Tic-Tac-Toe board.
 *
 * Initializes a 3x5 grid with spaces.
 * Sets the move counter to 0.
 */
PyramidTTT_Board::PyramidTTT_Board() : Board<char>(3, 5) {
    n_moves = 0;
    for (auto& row : board)
        for (auto& cell : row)
            cell = ' ';
}

/**
 * @brief Validates if a coordinate is part of the valid pyramid shape.
 *
 * Valid indices are:
 * - Row 0: Column 2 only.
 * - Row 1: Columns 1, 2, 3.
 * - Row 2: Columns 0 to 4.
 *
 * @param x The row index.
 * @param y The column index.
 * @return true If (x, y) is inside the pyramid structure.
 * @return false If (x, y) is outside the boundaries or valid shape.
 */
bool PyramidTTT_Board::is_valid_index(int x, int y) const {
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    if (x == 2) return y >= 0 && y <= 4;
    return false;
}

/**
 * @brief Updates the board with a player's move.
 *
 * Checks for boundary violations, invalid pyramid indices, and
 * whether the cell is already occupied before placing the symbol.
 *
 * @param move Pointer to the Move object containing coordinates and symbol.
 * @return true If the move was successfully placed.
 * @return false If the move is invalid or the cell is occupied.
 */
bool PyramidTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x(), y = move->get_y();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (!is_valid_index(x, y)) return false;
    if (board[x][y] != ' ' && board[x][y] != 0) return false;

    board[x][y] = move->get_symbol();
    n_moves++;
    return true;
}

/**
 * @brief Checks if the specified player has won.
 *
 * Delegates to the helper function `check_win_fast`.
 *
 * @param player Pointer to the player to check.
 * @return true If the player has a winning pattern.
 * @return false Otherwise.
 */
bool PyramidTTT_Board::is_win(Player<char>* player) {
    return check_win_fast(board, player->get_symbol());
}

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs if 9 moves have been made (board is full)
 * and no player has won.
 *
 * @param player Pointer to the current player (unused logic, but required by interface).
 * @return true If the game is a draw.
 * @return false Otherwise.
 */
bool PyramidTTT_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_win(player));
}

/**
 * @brief Checks if the player has lost.
 *
 * In this implementation, we only check for Wins or Draws.
 *
 * @param player Pointer to the player.
 * @return false Always returns false.
 */
bool PyramidTTT_Board::is_lose(Player<char>* player) {
    return false;
}

/**
 * @brief Determines if the game has ended.
 *
 * @param player Pointer to the player.
 * @return true If there is a win or a draw.
 * @return false If the game is still ongoing.
 */
bool PyramidTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// ==================== PyramidTTT_UI Class ====================

/**
 * @brief Constructs the UI for Pyramid Tic-Tac-Toe.
 *
 * Sets the game title and dimension information.
 */
PyramidTTT_UI::PyramidTTT_UI()
    : UI<char>(string(CYAN) + "Welcome to Pyramid Tic-Tac-Toe" + RESET, 3) {}


/**
 * @brief Factory method to create a new player.
 *
 * @param name Name of the player.
 * @param symbol Symbol assigned to the player ('X' or 'O').
 * @param type Type of the player (HUMAN or COMPUTER).
 * @return Player<char>* Pointer to the newly created Player object.
 */
Player<char>* PyramidTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Obtains the next move from the player.
 *
 * - If HUMAN: Prompts via console for coordinates.
 * - If COMPUTER: Calculates the best move using Minimax (calling solve_game).
 *
 * @param player Pointer to the player whose turn it is.
 * @return Move<char>* Pointer to the selected move.
 */
Move<char>* PyramidTTT_UI::get_move(Player<char>* player) {

    int x = -1, y = -1;

    if (player->get_type() == PlayerType::HUMAN) {
        string symColor = (player->get_symbol() == 'X') ? RED : BLUE;

        cout << "\n" << GREEN << player->get_name() << RESET
            << " (" << symColor << player->get_symbol() << RESET << ") turn.\n";
        cout << "Enter (row col): ";
        cin >> x >> y;

        // Input validation to prevent infinite loops on bad input types
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            return new Move<char>(-1, -1, player->get_symbol());
        }
    }
    else {
        // AI Logic: Find the best move
        cout << YELLOW << "\nComputer is thinking...\n" << RESET;

        char ai = player->get_symbol();
        char human = (ai == 'X') ? 'O' : 'X';

        // Cast generic board to Pyramid board to access matrix
        auto* brd = dynamic_cast<PyramidTTT_Board*>(player->get_board_ptr());
        vector<vector<char>> temp = brd->get_board_matrix();

        // Calculate current moves count
        int moves_played = 0;
        for (auto& r : temp)
            for (auto& c : r)
                if (c != ' ' && c != 0) moves_played++;

        int best_score = -10000;
        int best_r = -1, best_c = -1;

        // Optimized move order for the root call of Minimax
        int move_order[9][2] = {
            {1,2},{0,2},{2,2},
            {1,1},{1,3},
            {2,1},{2,3},
            {2,0},{2,4}
        };

        // Iterate through all possible moves to find the one with the highest Minimax score
        for (auto& mv : move_order) {
            int r = mv[0], c = mv[1];

            if (temp[r][c] == ' ' || temp[r][c] == 0) {
                temp[r][c] = ai; // Try move

                // Call Minimax for the opponent (minimizing step)
                int score = solve_game(temp, moves_played + 1, ai, human, false);

                temp[r][c] = ' '; // Undo move

                if (score > best_score) {
                    best_score = score;
                    best_r = r;
                    best_c = c;
                }
            }
        }

        x = best_r;
        y = best_c;

        cout << CYAN << player->get_name() << RESET
            << " chooses "
            << MAGENTA << "(" << x << ", " << y << ")" << RESET << "\n";
    }

    return new Move<char>(x, y, player->get_symbol());
}

/**
 * @brief Displays the board in a pyramid shape on the console.
 *
 * Formats the 3x5 matrix into a visual pyramid:
 * (0,2)
 * (1,1)(1,2)(1,3)
 * (2,0)(2,1)(2,2)(2,3)(2,4)
 *
 * @param matrix The 2D vector representing the board state.
 */
void PyramidTTT_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    int total_rows = matrix.size();
    int total_cols = 5;

    // Print Column Indices
    cout << "\n            ";
    for (int j = 0; j < total_cols; j++) cout << MAGENTA << j << RESET << "   ";
    cout << "\n";

    for (int i = 0; i < total_rows; i++) {
        // Calculate the valid range of columns for the current row to create a pyramid shape
        int start_col = 2 - i;
        int end_col = 2 + i;

        cout << MAGENTA << "         " << RESET;

        // Top border of cells
        for (int j = 0; j < total_cols; j++)
            cout << (j >= start_col && j <= end_col
                ? string(YELLOW) + "  ---" + RESET
                : "    ");
        cout << "\n";

        // Cell content and Row Indices
        cout << CYAN << "Row " << i << " -> " << RESET;
        for (int j = 0; j < total_cols; j++) {
            if (j >= start_col && j <= end_col) {
                if (j == start_col) cout << " " << YELLOW << "|" << RESET;

                char disp = (matrix[i][j] == 0 ? ' ' : matrix[i][j]);
                string colored;

                if (disp == 'X')
                    colored = string(RED) + "X" + RESET;
                else if (disp == 'O')
                    colored = string(BLUE) + "O" + RESET;
                else
                    colored = " ";

                cout << " " << colored << " "
                    << YELLOW << "|" << RESET << " ";
            }
            else cout << "    ";
        }
        cout << "\n";

        // Bottom border (only for the last row)
        if (i == total_rows - 1) {
            cout << "         ";
            for (int j = 0; j < total_cols; j++) cout << " " << YELLOW << " ---" << RESET;
            cout << "\n";
        }
    }
    cout << "\n";
}

// ==================== Main Driver ====================

/**
 * @brief Main function to run the Pyramid Tic-Tac-Toe game.
 *
 * Initializes the board, creates players (Human vs Human, or Human vs AI),
 * and starts the GameManager loop. Handles memory cleanup after the game ends.
 */
void playPyramidTTT() {
    UI<char>* ui = new PyramidTTT_UI();
    Board<char>* board = new PyramidTTT_Board();

    Player<char>* players[2];
    cout << MAGENTA << "--- Game Setup ---" << RESET << endl;

    for (int i = 0; i < 2; i++) {
        string name;
        int type_choice;

        cout << "Enter name for Player " << i + 1 << ": ";
        cin >> name;

        cout << "Choose type:\n1. Human  2. Computer\n";
        cin >> type_choice;

        char symbol = (i == 0 ? 'X' : 'O');
        PlayerType type = (type_choice == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN);

        players[i] = ui->create_player(name, symbol, type);
    }

    // Initialize Game Manager and start execution
    GameManager<char> game(board, players, ui);
    game.run();

    // Clean up dynamic memory
    delete players[0];
    delete players[1];
    delete board;
    delete ui;
}