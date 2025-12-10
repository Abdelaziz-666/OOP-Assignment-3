/**
 * @file Diamond_TicTacToe.cpp
 * @brief Implementation of the Diamond Tic-Tac-Toe game logic, AI, and UI.
 *
 * This file contains the logic for the 5x5 Diamond board, a "God Mode" AI using Minimax
 * with Alpha-Beta pruning and heuristic evaluation, and a console-based UI that renders
 * the board in a diamond shape with ANSI colors.
 */

#include "Diamond_TicTacToe.h"
#include <climits>
#include <iomanip>
#include <cmath>
#include <set>

 // =============================================================================
 // Diamond_Board Implementation
 // =============================================================================

 /**
  * @brief Constructs an empty 5x5 Diamond Tic-Tac-Toe board.
  *
  * Initializes the board matrix with 0 to represent empty cells.
  */
Diamond_Board::Diamond_Board() : Board<char>(5, 5) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = 0;
        }
    }
}

/**
 * @brief Applies a player's move to the board.
 *
 * Checks if the move coordinates are within bounds and the cell is empty.
 * If valid, updates the board and increments the move counter.
 *
 * @param move Pointer to the Move object containing coordinates and symbol.
 * @return true if the move was valid and applied, false otherwise.
 */
bool Diamond_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] != 0) return false;
    board[x][y] = move->get_symbol();
    n_moves++;
    return true;
}

/**
 * @brief Helper function to count consecutive symbols in a line.
 *
 * @param line A vector representing a row, column, or diagonal.
 * @param symbol The player symbol to count.
 * @return The maximum number of consecutive symbols found in that line.
 */
int Diamond_Board::count_consecutive(const vector<char>& line, char symbol) {
    int max_streak = 0;
    int current_streak = 0;
    for (char c : line) {
        if (c == symbol) {
            current_streak++;
            max_streak = max(max_streak, current_streak);
        }
        else {
            current_streak = 0;
        }
    }
    return max_streak;
}

/**
 * @brief Analyzes the board to detect lines of length 3 and 4.
 *
 * Scans all rows, columns, and diagonals to determine if the specified symbol
 * has achieved a streak of 3 or 4.
 *
 * @param symbol The player symbol to check.
 * @param has_3 Array to store if a line of 3 exists in [Row, Col, MainDiag, AntiDiag].
 * @param has_4 Array to store if a line of 4 exists in [Row, Col, MainDiag, AntiDiag].
 */
void Diamond_Board::get_line_stats(char symbol, bool has_3[], bool has_4[]) {
    for (int i = 0; i < 4; i++) { has_3[i] = false; has_4[i] = false; }
    // Check Rows
    for (int i = 0; i < rows; i++) {
        int streak = count_consecutive(board[i], symbol);
        if (streak >= 3) has_3[0] = true;
        if (streak >= 4) has_4[0] = true;
    }
    // Check Columns
    for (int j = 0; j < columns; j++) {
        vector<char> col_vec;
        for (int i = 0; i < rows; i++) col_vec.push_back(board[i][j]);
        int streak = count_consecutive(col_vec, symbol);
        if (streak >= 3) has_3[1] = true;
        if (streak >= 4) has_4[1] = true;
    }
    // Check Main Diagonals
    for (int k = -2; k <= 2; k++) {
        vector<char> diag;
        for (int i = 0; i < rows; i++) {
            int j = i + k;
            if (j >= 0 && j < columns) diag.push_back(board[i][j]);
        }
        if (diag.size() >= 3) {
            int streak = count_consecutive(diag, symbol);
            if (streak >= 3) has_3[2] = true;
            if (streak >= 4) has_4[2] = true;
        }
    }
    // Check Anti-Diagonals
    for (int sum = 2; sum <= 6; sum++) {
        vector<char> diag;
        for (int i = 0; i < rows; i++) {
            int j = sum - i;
            if (j >= 0 && j < columns) diag.push_back(board[i][j]);
        }
        if (diag.size() >= 3) {
            int streak = count_consecutive(diag, symbol);
            if (streak >= 3) has_3[3] = true;
            if (streak >= 4) has_4[3] = true;
        }
    }
}

/**
 * @brief Retrieves the coordinates of the cells contributing to a win.
 *
 * This function is used by the UI to highlight the winning combination.
 * It re-scans the board to find the specific lines that satisfy the win condition.
 *
 * @param symbol The winning player's symbol.
 * @return A vector of pairs representing the (row, col) coordinates of winning cells.
 */
vector<pair<int, int>> Diamond_Board::get_winning_coords(char symbol) {
    vector<pair<int, int>> winning_cells;

    vector<vector<pair<int, int>>> lines_4(4);
    vector<vector<pair<int, int>>> lines_3(4);

    // 1. Scan Rows
    for (int i = 0; i < rows; i++) {
        int streak = 0;
        vector<pair<int, int>> current_line;
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == symbol) {
                streak++;
                current_line.push_back({ i, j });
            }
            else {
                if (streak >= 4) lines_4[0] = current_line;
                else if (streak >= 3) lines_3[0] = current_line;
                streak = 0;
                current_line.clear();
            }
        }
        if (streak >= 4) lines_4[0] = current_line;
        else if (streak >= 3) lines_3[0] = current_line;
    }

    // 2. Scan Columns
    for (int j = 0; j < columns; j++) {
        int streak = 0;
        vector<pair<int, int>> current_line;
        for (int i = 0; i < rows; i++) {
            if (board[i][j] == symbol) {
                streak++;
                current_line.push_back({ i, j });
            }
            else {
                if (streak >= 4) lines_4[1] = current_line;
                else if (streak >= 3) lines_3[1] = current_line;
                streak = 0;
                current_line.clear();
            }
        }
        if (streak >= 4) lines_4[1] = current_line;
        else if (streak >= 3) lines_3[1] = current_line;
    }

    // 3. Scan Main Diagonals
    for (int k = -2; k <= 2; k++) {
        int streak = 0;
        vector<pair<int, int>> current_line;
        for (int i = 0; i < rows; i++) {
            int j = i + k;
            if (j >= 0 && j < columns) {
                if (board[i][j] == symbol) {
                    streak++;
                    current_line.push_back({ i, j });
                }
                else {
                    if (streak >= 4) lines_4[2] = current_line;
                    else if (streak >= 3) lines_3[2] = current_line;
                    streak = 0;
                    current_line.clear();
                }
            }
        }
        if (streak >= 4) lines_4[2] = current_line;
        else if (streak >= 3) lines_3[2] = current_line;
    }

    // 4. Scan Anti-Diagonals
    for (int sum = 2; sum <= 6; sum++) {
        int streak = 0;
        vector<pair<int, int>> current_line;
        for (int i = 0; i < rows; i++) {
            int j = sum - i;
            if (j >= 0 && j < columns) {
                if (board[i][j] == symbol) {
                    streak++;
                    current_line.push_back({ i, j });
                }
                else {
                    if (streak >= 4) lines_4[3] = current_line;
                    else if (streak >= 3) lines_3[3] = current_line;
                    streak = 0;
                    current_line.clear();
                }
            }
        }
        if (streak >= 4) lines_4[3] = current_line;
        else if (streak >= 3) lines_3[3] = current_line;
    }

    // Combine winning lines: One line of 4 AND one line of 3 in DIFFERENT directions
    for (int d4 = 0; d4 < 4; d4++) {
        for (int d3 = 0; d3 < 4; d3++) {
            if (d4 == d3) continue;
            if (!lines_4[d4].empty() && !lines_3[d3].empty()) {
                winning_cells.insert(winning_cells.end(), lines_4[d4].begin(), lines_4[d4].end());
                winning_cells.insert(winning_cells.end(), lines_3[d3].begin(), lines_3[d3].end());
                return winning_cells;
            }
        }
    }
    return winning_cells;
}

/**
 * @brief Checks if a player has won the game.
 *
 * Win Condition: A player must have at least one line of 4 consecutive symbols
 * AND at least one line of 3 consecutive symbols in DIFFERENT directions.
 *
 * @param player Pointer to the player checking for a win.
 * @return true if the win condition is met, false otherwise.
 */
bool Diamond_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();
    bool has_3[4] = { 0 };
    bool has_4[4] = { 0 };
    get_line_stats(symbol, has_3, has_4);
    for (int dir_4 = 0; dir_4 < 4; dir_4++) {
        for (int dir_3 = 0; dir_3 < 4; dir_3++) {
            if (dir_4 == dir_3) continue;
            if (has_4[dir_4] && has_3[dir_3]) return true;
        }
    }
    return false;
}

/**
 * @brief Checks if the player has lost.
 * Not used in this game implementation.
 * @return Always false.
 */
bool Diamond_Board::is_lose(Player<char>* player) { return false; }

/**
 * @brief Checks if the game is a draw.
 * @return true if the board is full (25 moves) and no winner exists.
 */
bool Diamond_Board::is_draw(Player<char>* player) {
    return (n_moves == 25 && !is_win(player));
}

/**
 * @brief Checks if the game is over (either win or draw).
 * @return true if the game has ended.
 */
bool Diamond_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// =============================================================================
// Diamond_Player (AI) Implementation
// =============================================================================

/**
 * @brief Constructs a Diamond Player (AI or Human).
 */
Diamond_Player::Diamond_Player(string name, char symbol, PlayerType type)
    : Player<char>(name, symbol, type) {}

// ===> UPDATED SCORING LOGIC (GOD MODE) <===
/**
 * @brief Heuristic scoring function for a single line on the board.
 *
 * This function assigns weights to lines based on the number of AI/Human symbols.
 * It uses a defensive strategy ("Paranoid") where penalties for opponent threats
 * are significantly higher than rewards for AI progress.
 *
 * @param line The line to evaluate.
 * @param ai_sym AI symbol.
 * @param hu_sym Human symbol.
 * @return Score for the line.
 */
int score_line(const vector<char>& line, char ai_sym, char hu_sym) {
    int score = 0;
    int ai_count = 0;
    int hu_count = 0;
    int empty_count = 0;

    for (char c : line) {
        if (c == ai_sym) ai_count++;
        else if (c == hu_sym) hu_count++;
        else empty_count++;
    }

    // AI Offensive (Try to win if safe)
    if (ai_count == 4 && empty_count >= 0) score += 100000; // WIN condition met
    else if (ai_count == 3 && empty_count >= 1) score += 2000; // Close to 4
    else if (ai_count == 2 && empty_count >= 2) score += 100;

    // AI Defensive (PARANOID BLOCKING)
    // If human has 4, we lost, so penalty is massive
    if (hu_count == 4 && empty_count >= 0) score -= 200000;
    // If human has 3, they are ONE move away from 4. THIS IS CRITICAL.
    // We increase penalty massively to force a block.
    else if (hu_count == 3 && empty_count >= 1) score -= 50000;
    // If human has 2, they are setting up. Block early.
    else if (hu_count == 2 && empty_count >= 2) score -= 5000;

    return score;
}

/**
 * @brief Evaluates the entire board state for the Minimax algorithm.
 *
 * Aggregates scores from all rows, columns, and diagonals using `score_line`.
 * Adds positional bonuses for controlling the center of the diamond.
 *
 * @param board Pointer to the board.
 * @param ai_symbol The AI's symbol.
 * @param human_symbol The opponent's symbol.
 * @return Total score of the board state.
 */
int Diamond_Player::evaluate_board(Diamond_Board* board, char ai_symbol, char human_symbol) {
    Player<char> tempAI("AI", ai_symbol, PlayerType::COMPUTER);
    Player<char> tempHuman("Human", human_symbol, PlayerType::HUMAN);

    if (board->is_win(&tempAI)) return 1000000;
    if (board->is_win(&tempHuman)) return -1000000;

    int total_score = 0;
    auto matrix = board->get_board_matrix();
    int rows = 5;
    int columns = 5;

    // Calculate score for all directions
    for (int i = 0; i < rows; i++) {
        total_score += score_line(matrix[i], ai_symbol, human_symbol);
    }
    for (int j = 0; j < columns; j++) {
        vector<char> col_vec;
        for (int i = 0; i < rows; i++) col_vec.push_back(matrix[i][j]);
        total_score += score_line(col_vec, ai_symbol, human_symbol);
    }
    for (int k = -2; k <= 2; k++) {
        vector<char> diag;
        for (int i = 0; i < rows; i++) {
            int j = i + k;
            if (j >= 0 && j < columns) diag.push_back(matrix[i][j]);
        }
        if (diag.size() >= 3) total_score += score_line(diag, ai_symbol, human_symbol);
    }
    for (int sum = 2; sum <= 6; sum++) {
        vector<char> diag;
        for (int i = 0; i < rows; i++) {
            int j = sum - i;
            if (j >= 0 && j < columns) diag.push_back(matrix[i][j]);
        }
        if (diag.size() >= 3) total_score += score_line(diag, ai_symbol, human_symbol);
    }

    // Positional Bonus: Center Control
    if (matrix[2][2] == ai_symbol) total_score += 50;
    if (matrix[2][2] == human_symbol) total_score -= 50;

    return total_score;
}

/**
 * @brief Minimax algorithm with Alpha-Beta pruning.
 *
 * Recursively explores the game tree to find the best move.
 *
 * @param board Pointer to the board.
 * @param depth Current recursion depth.
 * @param is_max True if maximizing player (AI), false if minimizing (Human).
 * @param alpha Alpha value for pruning.
 * @param beta Beta value for pruning.
 * @return The evaluation score of the board.
 */
int Diamond_Player::minimax(Diamond_Board* board, int depth, bool is_max, int alpha, int beta, char ai_symbol, char human_symbol) {
    Player<char> tempAI("AI", ai_symbol, PlayerType::COMPUTER);
    Player<char> tempHuman("Human", human_symbol, PlayerType::HUMAN);

    if (board->is_win(&tempAI)) return 1000000 + depth;
    if (board->is_win(&tempHuman)) return -1000000 - depth;
    if (board->is_draw(&tempAI) || depth == 0) {
        return evaluate_board(board, ai_symbol, human_symbol);
    }

    vector<pair<int, int>> moves;
    auto matrix = board->get_board_matrix();

    // Optimize search: Check center first
    if (matrix[2][2] == 0) moves.push_back({ 2,2 });

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (matrix[i][j] == 0 && !(i == 2 && j == 2)) moves.push_back({ i, j });
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == 0) moves.push_back({i, j});
        }
    }

    if (is_max) {
        int best = INT_MIN;
        for (auto m : moves) {
            board->set_cell(m.first, m.second, ai_symbol);
            board->increment_moves();
            best = max(best, minimax(board, depth - 1, false, alpha, beta, ai_symbol, human_symbol));
            board->set_cell(m.first, m.second, 0);
            board->decrement_moves();
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
            board->increment_moves(); 

            best = max(best, minimax(board, depth - 1, false, alpha, beta, ai_symbol, human_symbol));
            
            board->set_cell(m.first, m.second, 0);
            board->decrement_moves();

            alpha = max(alpha, best);
            if (beta <= alpha) break; 
        }
        return best;
    } else {
        int best = INT_MAX;
        for (auto m : moves) {
            board->set_cell(m.first, m.second, human_symbol);
            board->increment_moves();
            best = min(best, minimax(board, depth - 1, true, alpha, beta, ai_symbol, human_symbol));
            board->set_cell(m.first, m.second, 0);
            board->decrement_moves();

            best = min(best, minimax(board, depth - 1, true, alpha, beta, ai_symbol, human_symbol));
            
            board->set_cell(m.first, m.second, 0);
            board->decrement_moves();

            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

/**
 * @brief Determines the optimal move for the AI.
 *
 * Uses a "God Mode" strategy:
 * 1. Checks for immediate wins (Reflex Layer).
 * 2. Checks for immediate forced blocks (Reflex Layer).
 * 3. Uses Minimax with depth 4 for complex lookahead.
 *
 * @param board Pointer to the board.
 * @return Pointer to the calculated optimal Move.
 */
Move<char>* Diamond_Player::get_optimal_move(Board<char>* board) {
    Diamond_Board* d_board = dynamic_cast<Diamond_Board*>(board);
    if (!d_board) return new Move<char>(0, 0, this->symbol);

    char ai_sym = this->symbol;
    char hu_sym = (ai_sym == 'X') ? 'O' : 'X';

    vector<pair<int, int>> moves;
    auto matrix = d_board->get_board_matrix();
    if (matrix[2][2] == 0) moves.push_back({ 2,2 });
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (matrix[i][j] == 0 && !(i == 2 && j == 2)) moves.push_back({ i, j });

    // 1. Reflex: Instant Win Check
    for (auto m : moves) {
        d_board->set_cell(m.first, m.second, ai_sym);
        d_board->increment_moves();
        bool won = d_board->is_win(this);
        d_board->set_cell(m.first, m.second, 0);
        d_board->decrement_moves();
        if (won) return new Move<char>(m.first, m.second, ai_sym);
    }

    // 2. Reflex: Instant Block Check (Prevent loss)
    Player<char> tempHuman("Human", hu_sym, PlayerType::HUMAN);
    for (auto m : moves) {
        d_board->set_cell(m.first, m.second, hu_sym);
        d_board->increment_moves();
        bool lost = d_board->is_win(&tempHuman);
        d_board->set_cell(m.first, m.second, 0);
        d_board->decrement_moves();
        if (lost) return new Move<char>(m.first, m.second, ai_sym);
    }

    // 3. Minimax Search (Depth 4 for balance between speed and intelligence)
    int bestVal = INT_MIN;
    int bestX = -1, bestY = -1;
    int search_depth = 4;

    for (auto m : moves) {
        d_board->set_cell(m.first, m.second, ai_sym);
        d_board->increment_moves();

        int moveVal = minimax(d_board, search_depth, false, INT_MIN, INT_MAX, ai_sym, hu_sym);

Move<char>* Diamond_Player::get_optimal_move(Board<char>* board) {
    Diamond_Board* d_board = dynamic_cast<Diamond_Board*>(board);
    if (!d_board) return new Move<char>(0, 0, this->symbol); 

    char ai_sym = this->symbol;
    char hu_sym = (ai_sym == 'X') ? 'O' : 'X';
    
    int bestVal = INT_MIN;
    int bestX = -1, bestY = -1;

    vector<pair<int, int>> moves;
    auto matrix = d_board->get_board_matrix();
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == 0) moves.push_back({i, j});
        }
    }

    // Root of Minimax (Depth 3)
    for (auto m : moves) {
        d_board->set_cell(m.first, m.second, ai_sym);
        d_board->increment_moves();
        
        int moveVal = minimax(d_board, 3, false, INT_MIN, INT_MAX, ai_sym, hu_sym);
        
        d_board->set_cell(m.first, m.second, 0);
        d_board->decrement_moves();

        if (moveVal > bestVal) {
            bestVal = moveVal;
            bestX = m.first;
            bestY = m.second;
        }
    }
    if (bestX == -1) return new Move<char>(-1, -1, ai_sym);
    return new Move<char>(bestX, bestY, ai_sym);
}

    
    if (bestX == -1) return new Move<char>(-1, -1, ai_sym);

    return new Move<char>(bestX, bestY, ai_sym);
}


// =============================================================================
// Diamond_UI Implementation
// =============================================================================

/**
 * @brief Factory method to create players.
 * @return A new Player object (or Diamond_Player for AI).
 */
Player<char>* Diamond_UI::create_player(string& name, char symbol, PlayerType type) {
    if (type == PlayerType::COMPUTER)
        return new Diamond_Player(name, symbol, type);
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Gets a move from the user or calculates AI move.
 * @param player Pointer to the current player.
 * @return Pointer to the chosen Move.
 */
Move<char>* Diamond_UI::get_move(Player<char>* player) {
Player<char>* Diamond_UI::create_player(string& name, char symbol, PlayerType type) {
    if (type == PlayerType::COMPUTER) {
        return new Diamond_Player(name, symbol, type);
    }
    return new Player<char>(name, symbol, type);
}

Move<char>* Diamond_UI::get_move(Player<char>* player) {
    // 1. smart AI
    if (player->get_type() == PlayerType::COMPUTER) {
        Diamond_Player* ai_player = dynamic_cast<Diamond_Player*>(player);
        if (ai_player) {
            cout << "AI (" << player->get_name() << ") is calculating..." << endl;
            return ai_player->get_optimal_move(player->get_board_ptr());
        }
        auto matrix = player->get_board_ptr()->get_board_matrix();
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++)
                if (matrix[i][j] == 0) return new Move<char>(i, j, player->get_symbol());
        return new Move<char>(-1, -1, player->get_symbol());
    }
        
        // pick first empty cell if AI cast fails
        auto matrix = player->get_board_ptr()->get_board_matrix();
        for(int i=0; i<5; i++) {
            for(int j=0; j<5; j++) {
                if(matrix[i][j] == 0) {
                     return new Move<char>(i, j, player->get_symbol());
                }
            }
        }
        return new Move<char>(-1, -1, player->get_symbol());
    } 
    
    // 2. human Input
    int x, y;
    while (true) {
        cout << player->get_name() << " (" << player->get_symbol() << "), enter row and col (0-4): ";
        if (cin >> x >> y) {
            if (x >= 0 && x < 5 && y >= 0 && y < 5) {
                if (player->get_board_ptr()->get_board_matrix()[x][y] == 0)
                    return new Move<char>(x, y, player->get_symbol());
                else cout << "Cell occupied! Try again.\n";
            }
            else cout << "Out of bounds! Try again.\n";
        }
        else {
                if (player->get_board_ptr()->get_board_matrix()[x][y] == 0) {
                     return new Move<char>(x, y, player->get_symbol());
                } else {
                     cout << "Cell occupied! Try again.\n";
                }
            } else {
                cout << "Out of bounds! Try again.\n";
            }
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input format. Try again.\n";
        }
    }
}

/**
 * @brief Displays the board in a Diamond shape with ASCII formatting.
 * Uses ANSI colors: X (Red), O (Cyan).
 *
 * @param matrix The 5x5 board matrix.
 */
void Diamond_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty()) return;
    int n = 5;

    // ANSI Colors
    string RED = "\033[1;31m";
    string CYAN = "\033[1;36m";

    cout << "\n                  Diamond Board\n";
    cout << "          (Format: Row,Col inside cells)\n\n";
    // Loops to render diagonal rows for diamond visual effect
    for (int k = 0; k < 2 * n - 1; ++k) {
        int spaces = abs(n - 1 - k);
        for (int s = 0; s < spaces * 4; ++s) cout << " ";
        int i_start = max(0, k - (n - 1));
        int i_end = min(k, n - 1);
        for (int i = i_start; i <= i_end; ++i) {
            int j = k - i;
            char cell = matrix[i][j];
            if (cell == 0) cout << "[ " << i << "," << j << " ] ";
            else {
                if (cell == 'X') cout << "[  " << RED << cell << RESET << "  ] ";
                else if (cell == 'O') cout << "[  " << CYAN << cell << RESET << "  ] ";
                else cout << "[  " << cell << "  ] ";
            }
        }
        cout << "\n\n";
    }
    cout << endl;
}

/**
 * @brief Displays the final board with winning cells highlighted in Green.
 *
 * @param matrix The board matrix.
 * @param winning_cells Coordinates of the cells that caused the win.
 */
void Diamond_UI::display_winning_board(const vector<vector<char>>& matrix, vector<pair<int, int>>& winning_cells) {
    if (matrix.empty()) return;
    int n = 5;

    set<pair<int, int>> win_set(winning_cells.begin(), winning_cells.end());

    string RED = "\033[1;31m";
    string CYAN = "\033[1;36m";
    string GREEN = "\033[1;32m";

    cout << "\n                  FINAL BOARD\n";
    cout << "          (Winning cells are colored GREEN)\n\n";

    for (int k = 0; k < 2 * n - 1; ++k) {
        int spaces = abs(n - 1 - k);
        for (int s = 0; s < spaces * 4; ++s) cout << " ";

        int i_start = max(0, k - (n - 1));
        int i_end = min(k, n - 1);

        for (int i = i_start; i <= i_end; ++i) {
            int j = k - i;
            char cell = matrix[i][j];

            bool is_winner = win_set.count({ i, j });

            if (cell == 0) {
                cout << "[ " << i << "," << j << " ] ";
            }
            else {
                if (is_winner) {
                    cout << GREEN << "[  " << cell << "  ] " << RESET;
                }
                else {
                    if (cell == 'X') cout << "[  " << RED << cell << RESET << "  ] ";
                    else if (cell == 'O') cout << "[  " << CYAN << cell << RESET << "  ] ";
                    else cout << "[  " << cell << "  ] ";
                }
            }
        }
        cout << "\n\n";
    }
    cout << endl;
}

// =============================================================================
// Launcher Function
// =============================================================================

/**
 * @brief Main game loop for Diamond Tic-Tac-Toe.
 *
 * Initializes board, UI, and players. Manages turn rotation, move validation,
 * win/draw checks, and proper memory cleanup.
 */
void playDiamondTTT() {
    Diamond_UI* ui = new Diamond_UI();
    Diamond_Board* board = new Diamond_Board();
    Player<char>** players = ui->setup_players();

    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    ui->display_board_matrix(board->get_board_matrix());
    Player<char>* currentPlayer = players[0];
    bool game_over = false;

    while (!game_over) {
        for (int i : {0, 1}) {
            currentPlayer = players[i];
            Move<char>* move = ui->get_move(currentPlayer);

            while (!board->update_board(move)) {
                cout << "Invalid Move! Try again.\n";
                move = ui->get_move(currentPlayer);
            }

            ui->display_board_matrix(board->get_board_matrix());

            if (board->is_win(currentPlayer)) {
                vector<pair<int, int>> win_cells = board->get_winning_coords(currentPlayer->get_symbol());
                ui->display_winning_board(board->get_board_matrix(), win_cells);

                cout << "\n***********************************\n";
                cout << " CONGRATULATIONS! " << currentPlayer->get_name() << " WINS! \n";
                cout << "***********************************\n";
                game_over = true;
                break;
            }
            if (board->is_draw(currentPlayer)) {
                cout << "Draw!\n";
                game_over = true;
                break;
            }
        }
    }
// =============================================================================
// Launcher Function
// =============================================================================
void playDiamondTTT() {
    Diamond_UI* ui = new Diamond_UI();
    Diamond_Board* board = new Diamond_Board();

    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();
    delete board;
    delete ui;
    delete players[0];
    delete players[1];
    delete[] players;
}