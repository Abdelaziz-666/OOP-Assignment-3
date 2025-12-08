/**
 * @file TTT_4X4.cpp
 * @brief Implementation of the 4x4 Moving Tic-Tac-Toe game mechanics and AI.
 *
 * This file contains the complete logic for the board management, the user interface,
 * and a smart AI opponent.
 *
 * **Key Features:**
 * - **Moving Mechanics:** Tokens are placed initially and then moved to adjacent empty cells.
 * - **Smart AI:** Uses Minimax algorithm optimized with Alpha-Beta Pruning.
 * - **Heuristic Evaluation:** Scores board states based on "potential" wins (2-in-a-row)
 * to play intelligently even when a win isn't immediately available.
 * - **Colored UI:** Uses ANSI escape codes for a visually distinct terminal experience.
 *

 */

#include "TTT_4X4.h"
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <limits> // Required for INT_MAX, INT_MIN

using namespace std;



 /**
  * @defgroup GlobalVars Global Variables
  * @brief Global variables used to handle coordinate transfer between the UI and Board classes.
  *
  * The generic `Move` class usually only stores the destination (x, y).
  * Since this game requires moving a piece *from* a location *to* a location,
  * we use these globals to temporarily store the source coordinates during the move creation process.
  * @{
  */
int g_from_x = -1; ///< Stores the source row index for the current move.
int g_from_y = -1; ///< Stores the source column index for the current move.
/** @} */

// =================== TTT4_Board Implementation ===================

/**
 * @brief Constructor: Initializes the 4x4 Board.
 *
 * Sets the board dimensions to 4x4, fills all cells with the blank symbol,
 * and calls `init_start_positions()` to set up the game board according to rules.
 */
TTT4_Board::TTT4_Board() : Board<char>(4, 4) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    init_start_positions();
}

/**
 * @brief Sets initial token positions on the board.
 *
 * The standard setup for 4x4 Moving Tic-Tac-Toe places:
 * - Row 0: O X O X
 * - Row 3: X O X O
 * This ensures a balanced start for both players.
 */
void TTT4_Board::init_start_positions() {
    board[0][0] = 'O'; board[0][1] = 'X';
    board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O';
    board[3][2] = 'X'; board[3][3] = 'O';
}

/**
 * @brief Renders the board grid to the console.
 *
 * This function handles the visual representation of the game state.
 * It uses the defined ANSI color macros to distinguish players and grid lines.
 *
 * @param matrix The 2D vector representing the current board state.
 */
void TTT4_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = matrix.size();
    int cols = matrix[0].size();
    int cell_width = 2;

    // Print Column Indices
    cout << CYAN << "\n  ";
    for (int j = 0; j < cols; ++j)
        cout << setw(cell_width + 1) << j << " ";
    cout << RESET << "\n   "
        << CYAN << string((cell_width + 2) * cols, '-') << RESET << "\n";

    for (int i = 0; i < rows; ++i) {
        // Print Row Index
        cout << CYAN << setw(2) << i << RESET << " |";
        for (int j = 0; j < cols; ++j) {
            char c = matrix[i][j];
            if (c == 'X')
                cout << RED << setw(cell_width) << "X" << RESET << " |";
            else if (c == 'O')
                cout << BLUE << setw(cell_width) << "O" << RESET << " |";
            else
                cout << WHITE << setw(cell_width) << "." << RESET << " |";
        }
        cout << "\n   " << CYAN << string((cell_width + 2) * cols, '-') << RESET << "\n";
    }
    cout << endl;
}

/**
 * @brief Core Logic: Validates and executes a move.
 *
 * This function enforces the game rules for moving a token:
 * 1. **Bounds Check:** Source and destination must be within 0-3.
 * 2. **Ownership Check:** The source cell must contain the current player's symbol.
 * 3. **Emptiness Check:** The destination cell must be empty (blank).
 * 4. **Adjacency Check:** The move must be exactly one step Horizontal or Vertical.
 * (Calculated using Manhattan distance logic).
 *
 * @param from_x Source row.
 * @param from_y Source column.
 * @param to_x Destination row.
 * @param to_y Destination column.
 * @param symbol The symbol of the player making the move.
 * @return true If the move is valid and executed.
 * @return false If the move is illegal.
 */
bool TTT4_Board::move_token(int from_x, int from_y, int to_x, int to_y, char symbol) {
    // Check bounds
    if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4 ||
        to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4) return false;

    // Check ownership and that destination is blank
    if (board[from_x][from_y] != symbol || board[to_x][to_y] != blank_symbol) return false;

    // Check Adjacency: Either X changes by 1 (same Y) OR Y changes by 1 (same X)
    if (!((abs(from_x - to_x) == 1 && from_y == to_y) || (abs(from_y - to_y) == 1 && from_x == to_x)))
        return false;

    // Perform move
    board[to_x][to_y] = symbol;
    board[from_x][from_y] = blank_symbol;
    return true;
}

/**
 * @brief Interface implementation to update the board.
 *
 * Acts as a wrapper for `move_token`. It retrieves the source coordinates
 * from the global variables `g_from_x` and `g_from_y` which were set by the UI.
 *
 * @param move Pointer to the Move object containing destination coordinates.
 * @return true if the board was updated successfully.
 */
bool TTT4_Board::update_board(Move<char>* move) {
    extern int g_from_x, g_from_y;
    return move_token(g_from_x, g_from_y, move->get_x(), move->get_y(), move->get_symbol());
}

/**
 * @brief Checks if the player loses.
 *
 * In this game variant, there is no specific "losing condition" other than
 * the opponent winning. Therefore, this always returns false.
 *
 * @param player The player to check.
 * @return false Always.
 */
bool TTT4_Board::is_lose(Player<char>* player) { return false; }

/**
 * @brief Checks if the game is a draw.
 *
 * In the context of the generic board interface, a draw is often defined
 * by having no empty cells left.
 *
 * @param player The player to check.
 * @return true If no blank cells remain on the board.
 */
bool TTT4_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (board[i][j] == blank_symbol) return false;
    return true;
}

/**
 * @brief Checks for a winning condition.
 *
 * Scans the board to see if the player has aligned 3 tokens in a row.
 * Checks:
 * - 4 Rows
 * - 4 Columns
 * - All valid Diagonals (Main and Anti)
 *
 * @param player The player to check.
 * @return true If the player has 3 consecutive symbols.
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
 * @brief Checks if the game is over.
 * @param player The player to check.
 * @return true If there is a win or a draw.
 */
bool TTT4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// =================== TTT4_UI Implementation ===================

/**
 * @brief Constructor for the UI.
 *
 * Sets the window title/header using a Magenta color code for style.
 */
TTT4_UI::TTT4_UI() : UI<char>(MAGENTA "Welcome to 4x4 Moving Tic-Tac-Toe" RESET, 3) {}

// =================== AI ENGINE (Alpha-Beta) ===================

/**
 * @brief Heuristic Evaluation Function.
 *
 * This function assigns a numerical score to a specific board state.
 * It is used by the Minimax algorithm to determine how "good" a move is
 * when the game hasn't ended yet.
 *
 * **Scoring Rules:**
 * - **Victory:** +1000 points.
 * - **Defeat:** -1000 points.
 * - **Strategic Advantage:** +10 points for having 2 pieces in a row (potential win).
 * - **Strategic Disadvantage:** -10 points if the opponent has 2 pieces in a row.
 *
 * @param board The board state to evaluate.
 * @param maxSym The symbol of the maximizing player (AI).
 * @param minSym The symbol of the minimizing player (Opponent).
 * @return int The calculated score.
 */
int evaluate_board_state(TTT4_Board& board, char maxSym, char minSym) {
    Player<char> maxP("AI", maxSym, PlayerType::AI);
    Player<char> minP("OPP", minSym, PlayerType::AI);

    // Prioritize winning immediately
    if (board.is_win(&maxP)) return 1000;
    if (board.is_win(&minP)) return -1000;

    int score = 0;
    const auto& b = board.get_board_matrix();

    // Lambda to check a specific line of 3 cells
    auto check_line = [&](char c1, char c2, char c3) {
        int maxC = (c1 == maxSym) + (c2 == maxSym) + (c3 == maxSym);
        int minC = (c1 == minSym) + (c2 == minSym) + (c3 == minSym);

        if (maxC == 2 && minC == 0) return 10;   // Good: AI attacking
        if (minC == 2 && maxC == 0) return -10;  // Bad: Opponent attacking
        return 0;
        };

    // Scan Rows & Cols
    for (int i = 0; i < 4; i++) {
        score += check_line(b[i][0], b[i][1], b[i][2]);
        score += check_line(b[i][1], b[i][2], b[i][3]);
        score += check_line(b[0][i], b[1][i], b[2][i]);
        score += check_line(b[1][i], b[2][i], b[3][i]);
    }

    // Scan Diagonals
    score += check_line(b[0][0], b[1][1], b[2][2]);
    score += check_line(b[1][1], b[2][2], b[3][3]);
    score += check_line(b[0][1], b[1][2], b[2][3]);
    score += check_line(b[1][0], b[2][1], b[3][2]);

    score += check_line(b[0][2], b[1][1], b[2][0]);
    score += check_line(b[0][3], b[1][2], b[2][1]);
    score += check_line(b[1][2], b[2][1], b[3][0]);
    score += check_line(b[1][3], b[2][2], b[3][1]);

    return score;
}

/**
 * @brief Minimax Algorithm with Alpha-Beta Pruning.
 *
 * A recursive function that simulates future game states to find the optimal move.
 *
 * **Optimization (Alpha-Beta Pruning):**
 * - Keeps track of `alpha` (best max score) and `beta` (best min score).
 * - If a branch is found to be worse than a previously known option, it stops searching that branch.
 *
 * @param board Current board state.
 * @param mySymbol AI's symbol.
 * @param oppSymbol Opponent's symbol.
 * @param depth Current recursion depth (starts at max and decreases).
 * @param alpha The best score the maximizer can guarantee.
 * @param beta The best score the minimizer can guarantee.
 * @param fromX [Out] Best move source X.
 * @param fromY [Out] Best move source Y.
 * @param toX [Out] Best move dest X.
 * @param toY [Out] Best move dest Y.
 * @param isMaxPlayer True if it is the AI's turn to simulate.
 * @return int The best score found for the current board state.
 */
int minimax_alpha_beta(
    TTT4_Board& board,
    char mySymbol,
    char oppSymbol,
    int depth,
    int alpha,
    int beta,
    int& fromX,
    int& fromY,
    int& toX,
    int& toY,
    bool isMaxPlayer
) {
    // Evaluate the board if at terminal state or max depth
    int score = evaluate_board_state(board, mySymbol, oppSymbol);
    if (abs(score) == 1000 || depth == 0) {
        return score;
    }

    int bestScore = isMaxPlayer ? -100000 : 100000;

    // Loop through board to find pieces to move
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {

            char currentSym = board.get_board_matrix()[row][col];
            bool isOwner = isMaxPlayer ? (currentSym == mySymbol) : (currentSym == oppSymbol);

            // Only attempt to move pieces that belong to the current player in simulation
            if (isOwner) {
                int dirX[] = { 1, -1, 0, 0 };
                int dirY[] = { 0, 0, 1, -1 };

                // Try all 4 adjacent directions
                for (int dir = 0; dir < 4; dir++) {
                    int nextX = row + dirX[dir];
                    int nextY = col + dirY[dir];

                    // Check if the adjacent cell is valid and empty
                    if (nextX >= 0 && nextX < 4 && nextY >= 0 && nextY < 4 &&
                        board.get_board_matrix()[nextX][nextY] == TTT4_Board::blank_symbol) {

                        // Simulate Move
                        TTT4_Board tempBoard = board;
                        tempBoard.move_token(row, col, nextX, nextY, isMaxPlayer ? mySymbol : oppSymbol);

                        int fX, fY, tX, tY; // Dummies for recursive calls

                        // Recursive Call
                        int val = minimax_alpha_beta(
                            tempBoard, mySymbol, oppSymbol, depth - 1,
                            alpha, beta, fX, fY, tX, tY, !isMaxPlayer
                        );

                        // Update Best Score and Alpha/Beta
                        if (isMaxPlayer) {
                            if (val > bestScore) {
                                bestScore = val;
                                fromX = row; fromY = col;
                                toX = nextX; toY = nextY;
                            }
                            alpha = max(alpha, bestScore);
                        }
                        else {
                            if (val < bestScore) {
                                bestScore = val;
                                fromX = row; fromY = col;
                                toX = nextX; toY = nextY;
                            }
                            beta = min(beta, bestScore);
                        }

                        // Pruning Step
                        if (beta <= alpha) {
                            return bestScore;
                        }
                    }
                }
            }
        }
    }
    return bestScore;
}

/**
 * @brief Handles input for the next move.
 *
 * - If **HUMAN**: Prompts the user for coordinates using colored text.
 * - If **COMPUTER**: Runs the `minimax_alpha_beta` algorithm to calculate the best move.
 *
 * @param player The player whose turn it is.
 * @return Move<char>* A pointer to the new Move object.
 */
Move<char>* TTT4_UI::get_move(Player<char>* player) {
    int to_x = -1, to_y = -1;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << YELLOW << player->get_name() << "'s turn." << RESET
            << " Enter from_x from_y to_x to_y (0-3): ";
        cin >> g_from_x >> g_from_y >> to_x >> to_y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        char my_symbol = player->get_symbol();
        char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';

        int best_from_x = -1, best_from_y = -1, best_to_x = -1, best_to_y = -1;

        TTT4_Board board_copy = *dynamic_cast<TTT4_Board*>(player->get_board_ptr());

        cout << MAGENTA << "Computer is thinking..." << RESET << endl;

        // Run Minimax with Depth 5 for optimal performance vs speed
        minimax_alpha_beta(
            board_copy,
            my_symbol,
            opp_symbol,
            5,          // Depth
            -100000,    // Alpha
            100000,     // Beta
            best_from_x, best_from_y, best_to_x, best_to_y,
            true
        );

        // Store result in globals
        g_from_x = best_from_x;
        g_from_y = best_from_y;
        to_x = best_to_x;
        to_y = best_to_y;

        cout << GREEN << player->get_name() << " (SMART AI) moves from "
            << g_from_x << "," << g_from_y << " to "
            << to_x << "," << to_y << RESET << endl;
    }

    return new Move<char>(to_x, to_y, player->get_symbol());
}

/**
 * @brief Factory method to create a Player object.
 *
 * @param name The name of the player.
 * @param symbol The symbol of the player ('X' or 'O').
 * @param type The type of the player (HUMAN or COMPUTER).
 * @return Player<char>* Pointer to the created Player.
 */
Player<char>* TTT4_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// =================== playTTT4x4 ===================

/**
 * @brief Main execution function for the 4x4 Tic-Tac-Toe game.
 *
 * This function handles the initial setup:
 * 1. Initializes UI and Board.
 * 2. Asks for player names and types (Human/Computer).
 * 3. Instantiates the GameManager and runs the game loop.
 * 4. Cleans up dynamically allocated memory upon completion.
 */
void playTTT4x4() {
    TTT4_UI* ui = new TTT4_UI();
    TTT4_Board* board = new TTT4_Board();
    Player<char>* players[2];
    string name;
    int type_choice;

    cout << MAGENTA << "--- Game Setup ---" << RESET << endl;

    // Player 1 Setup
    cout << "Enter name for Player 1: "; cin >> name;
    cout << "Is Player 1 \n1. Human \n2. Computer\n "; cin >> type_choice;
    players[0] = ui->create_player(name, 'X', (type_choice == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN));

    // Player 2 Setup
    cout << "Enter name for Player 2: "; cin >> name;
    cout << "Is Player 2 \n1. Human \n2. Computer\n "; cin >> type_choice;
    players[1] = ui->create_player(name, 'O', (type_choice == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN));

    // Run Game
    GameManager<char> game(board, players, ui);
    game.run();

    // Memory Cleanup
    delete players[0]; delete players[1]; delete board; delete ui;
}