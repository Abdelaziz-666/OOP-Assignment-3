/**
 * @file TTT_4X4.cpp
 * @brief Full implementation of the 4x4 Moving Tic-Tac-Toe game mechanics.
 *
 * This file contains the complete logic for board manipulation, AI decision making (Minimax),
 * and the game loop. It implements all abstract methods defined in the generic BoardGame classes.
 */

 /**
  * @mainpage 4x4 Moving Tic-Tac-Toe Documentation
  *
  * @section intro_sec Introduction
  * A strategy board game variant played on a 4x4 grid.
  *
  * @section rules_sec Rules
  * - **Grid**: 4x4.
  * - **Pieces**: 4 'X' and 4 'O' tokens pre-placed.
  * - **Action**: Move existing tokens to adjacent empty cells.
  * - **Goal**: Align 3 tokens (Horizontal, Vertical, Diagonal).
  *
  * @section structure_sec Structure
  * - TTT4_Board: Handles the logic (Inherits from Board).
  * - TTT4_UI: Handles the view and input (Inherits from UI).
  * - minimax: The AI engine (Free function).
  */

#include "TTT_4X4.h"
#include <iomanip>
#include <cmath>
#include <algorithm>

using namespace std;

/**
 * @defgroup GlobalVars Global Variables
 * @brief Global variables to handle coordinate transfer for the Move class.
 * @{
 */
int g_from_x = -1; ///< Stores source row for the move.
int g_from_y = -1; ///< Stores source column for the move.
/** @} */

// =================== TTT4_Board Implementation ===================

/**
 * @brief Constructor: Initializes the 4x4 Board.
 *
 * Calls the base Board constructor and sets up the initial pieces.
 */
TTT4_Board::TTT4_Board() : Board<char>(4, 4) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    init_start_positions();
}

/**
 * @brief Renders the board to the console.
 * \reimplements UI::display_board_matrix
 *
 * Implementation details:
 * Uses ANSI color codes (Red for X, Blue for O) and draws a grid.
 */
void TTT4_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = matrix.size();
    int cols = matrix[0].size();
    int cell_width = 2;

    cout << CYAN << "\n  ";
    for (int j = 0; j < cols; ++j)
        cout << setw(cell_width + 1) << j << " ";
    cout << RESET << "\n   "
        << CYAN << string((cell_width + 2) * cols, '-') << RESET << "\n";

    for (int i = 0; i < rows; ++i) {
        cout << CYAN << setw(2) << i << RESET << " |";
        for (int j = 0; j < cols; ++j) {
            char c = matrix[i][j];
            if (c == 'X') cout << RED << setw(cell_width) << "X" << RESET << " |";
            else if (c == 'O') cout << BLUE << setw(cell_width) << "O" << RESET << " |";
            else cout << WHITE << setw(cell_width) << "." << RESET << " |";
        }
        cout << "\n   " << CYAN << string((cell_width + 2) * cols, '-') << RESET << "\n";
    }
    cout << endl;
}

/**
 * @brief Sets initial token positions.
 * @note This is a private helper function specific to TTT4 rules.
 */
void TTT4_Board::init_start_positions() {
    board[0][0] = 'O'; board[0][1] = 'X';
    board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O';
    board[3][2] = 'X'; board[3][3] = 'O';
}

/**
 * @brief Core Logic: Moves a token from (from_x, from_y) to (to_x, to_y).
 *
 * Validates:
 * 1. Bounds check.
 * 2. Ownership check.
 * 3. Destination empty check.
 * 4. Adjacency check (Manhattan distance == 1).
 *
 * @return true if move is valid and executed.
 */
bool TTT4_Board::move_token(int from_x, int from_y, int to_x, int to_y, char symbol) {
    if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4 ||
        to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4) return false;
    if (board[from_x][from_y] != symbol || board[to_x][to_y] != blank_symbol) return false;
    if (!((abs(from_x - to_x) == 1 && from_y == to_y) || (abs(from_y - to_y) == 1 && from_x == to_x)))
        return false;

    board[to_x][to_y] = symbol;
    board[from_x][from_y] = blank_symbol;
    return true;
}

/**
 * @brief Applies the move to the board.
 * \reimplements Board::update_board
 *
 * @param move The move object containing destination.
 * @note Uses global `g_from_x` and `g_from_y` for source coordinates.
 */
bool TTT4_Board::update_board(Move<char>* move) {
    extern int g_from_x, g_from_y;
    return move_token(g_from_x, g_from_y, move->get_x(), move->get_y(), move->get_symbol());
}

/**
 * @brief Checks if the player loses.
 * \reimplements Board::is_lose
 * @return Always false (Game is won, not lost).
 */
bool TTT4_Board::is_lose(Player<char>* player) { return false; }

/**
 * @brief Checks if the game is a draw.
 * \reimplements Board::is_draw
 * @return true if no blank cells remain.
 */
bool TTT4_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (board[i][j] == blank_symbol) return false;
    return true;
}

/**
 * @brief Checks for a winning condition.
 * \reimplements Board::is_win
 *
 * Scans for 3 consecutive symbols in:
 * - Rows (0-3)
 * - Columns (0-3)
 * - Main and Anti Diagonals
 */
bool TTT4_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    // Rows and columns
    for (int i = 0; i < 4; i++)
        for (int j = 0; j <= 1; j++)
            if ((board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) ||
                (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s))
                return true;

    // Diagonals
    if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][1] == s && board[1][2] == s && board[2][3] == s) ||
        (board[1][0] == s && board[2][1] == s && board[3][2] == s) ||
        (board[1][1] == s && board[2][2] == s && board[3][3] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][3] == s && board[1][2] == s && board[2][1] == s) ||
        (board[1][2] == s && board[2][1] == s && board[3][0] == s) ||
        (board[1][3] == s && board[2][2] == s && board[3][1] == s))
        return true;

    return false;
}

/**
 * @brief Checks game over state.
 * \reimplements Board::game_is_over
 */
bool TTT4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// =================== TTT4_UI Implementation ===================

/**
 * @brief UI Constructor.
 */
TTT4_UI::TTT4_UI() : UI<char>(MAGENTA "Welcome to 4x4 Moving Tic-Tac-Toe" RESET, 3) {}

/**
 * @brief Minimax Algorithm (Free Function).
 *
 * Recursively determines the best move score.
 *
 * @param board Current board state.
 * @param mySymbol AI Symbol.
 * @param oppSymbol Opponent Symbol.
 * @param depth Search depth.
 * @param fromX Output: Best source X.
 * @param fromY Output: Best source Y.
 * @param toX Output: Best dest X.
 * @param toY Output: Best dest Y.
 * @param isMaxPlayer Maximizing or Minimizing.
 * @return Best score.
 */
int minimax(TTT4_Board& board, char mySymbol, char oppSymbol, int depth, int& fromX, int& fromY, int& toX, int& toY, bool isMaxPlayer) {
    Player<char> me("AI", mySymbol, PlayerType::AI);
    Player<char> opp("OPP", oppSymbol, PlayerType::AI);

    if (board.is_win(&me)) return 10;
    if (board.is_win(&opp)) return -10;
    if (depth == 0) return 0;

    int bestScore = isMaxPlayer ? -1000 : 1000;

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            bool isMyPiece = isMaxPlayer ? (board.get_board_matrix()[row][col] == mySymbol) : (board.get_board_matrix()[row][col] == oppSymbol);

            if (isMyPiece) {
                int dirX[] = { 1, -1, 0, 0 };
                int dirY[] = { 0, 0, 1, -1 };

                for (int dir = 0; dir < 4; dir++) {
                    int nextX = row + dirX[dir];
                    int nextY = col + dirY[dir];
                    bool insideBoard = nextX >= 0 && nextX < 4 && nextY >= 0 && nextY < 4;

                    if (insideBoard && board.get_board_matrix()[nextX][nextY] == TTT4_Board::blank_symbol) {
                        TTT4_Board tempBoard = board;
                        tempBoard.move_token(row, col, nextX, nextY, isMaxPlayer ? mySymbol : oppSymbol);
                        int tmpFromX, tmpFromY, tmpToX, tmpToY;
                        int score = minimax(tempBoard, mySymbol, oppSymbol, depth - 1, tmpFromX, tmpFromY, tmpToX, tmpToY, !isMaxPlayer);

                        if (isMaxPlayer && score > bestScore) {
                            bestScore = score; fromX = row; fromY = col; toX = nextX; toY = nextY;
                        }
                        else if (!isMaxPlayer && score < bestScore) {
                            bestScore = score;
                        }
                    }
                }
            }
        }
    }
    return bestScore;
}

/**
 * @brief Gets the next move.
 * \reimplements UI::get_move
 *
 * Handles Human input (cin) and AI input (minimax).
 */
Move<char>* TTT4_UI::get_move(Player<char>* player) {
    int to_x = -1, to_y = -1;
    if (player->get_type() == PlayerType::HUMAN) {
        cout << YELLOW << player->get_name() << "'s turn. Enter from_x from_y to_x to_y (0-3): " << RESET;
        cin >> g_from_x >> g_from_y >> to_x >> to_y;
    }
    else if (player->get_type() == PlayerType::AI) {
        char my_symbol = player->get_symbol();
        char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';
        int best_from_x = -1, best_from_y = -1, best_to_x = -1, best_to_y = -1;
        TTT4_Board board_copy = *dynamic_cast<TTT4_Board*>(player->get_board_ptr());
        minimax(board_copy, my_symbol, opp_symbol, 3, best_from_x, best_from_y, best_to_x, best_to_y, true);
        g_from_x = best_from_x; g_from_y = best_from_y; to_x = best_to_x; to_y = best_to_y;
        cout << GREEN << player->get_name() << " (SMART AI) moves from " << g_from_x << "," << g_from_y << " to " << to_x << "," << to_y << RESET << endl;
    }
    return new Move<char>(to_x, to_y, player->get_symbol());
}

/**
 * @brief Creates a Player.
 * \reimplements UI::create_player
 */
Player<char>* TTT4_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// =================== Main Driver ===================

/**
 * @brief Main execution function.
 * Initializes game components and runs the loop.
 */
void playTTT4x4() {
    TTT4_UI* ui = new TTT4_UI();
    TTT4_Board* board = new TTT4_Board();
    Player<char>* players[2];
    string name;
    int type_choice;

    cout << "Enter name for Player 1: "; cin >> name;
    cout << "Is Player 1 \n1. Human \n2. Computer\n "; cin >> type_choice;
    players[0] = ui->create_player(name, 'X', (type_choice == 2 ? PlayerType::AI : PlayerType::HUMAN));

    cout << "Enter name for Player 2: "; cin >> name;
    cout << "Is Player 2 \n1. Human \n2. Computer\n "; cin >> type_choice;
    players[1] = ui->create_player(name, 'O', (type_choice == 2 ? PlayerType::AI : PlayerType::HUMAN));

    GameManager<char> game(board, players, ui);
    game.run();

    delete players[0]; delete players[1]; delete board; delete ui;
}