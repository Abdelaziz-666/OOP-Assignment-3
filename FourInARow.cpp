/**
 * @file FourInARow.cpp
 * @brief Implementation of the Four-in-a-Row (Connect 4) game logic and AI.
 *
 * This file contains the core mechanics for Four-in-a-Row, including:
 * - Board representation with gravity logic
 * - Win/draw detection
 * - UI display with colored pieces
 * - AI using Minimax with alpha-beta pruning
 * - Main game loop for Human vs Human, Human vs AI, or AI vs AI
 */

#include "FourInARow.h"
#include <iostream>
#include <algorithm> // for max, min
#include <climits>   // for INT_MIN, INT_MAX

using namespace std;


/**
 * @brief Constructs a 6x7 Four-in-a-Row board.
 *
 * Initializes the board with empty spaces (' ') and sets up move counter.
 */

FourInARow_Board::FourInARow_Board() : Board<char>(6, 7) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = ' ';
        }
    }
}
/**
 * @brief Destroys the FourInARow_Board object.
 *
 * Currently no dynamic memory is used inside the board.
 */

FourInARow_Board::~FourInARow_Board() {}
/**
 * @brief Returns the lowest available row in a given column.
 *
 * Implements gravity logic: pieces fall to the lowest empty cell.
 *
 * @param col Column index (0-6)
 * @return Row index where the piece can be placed, or -1 if column is full.
 */

int FourInARow_Board::get_available_row(int col) const {
    if (col < 0 || col >= columns) return -1;
    // Iterate from bottom (row 5) to top (row 0)
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == ' ') return i;
    }
    return -1;
}
/**
 * @brief Places a move in the board according to gravity rules.
 *
 * @param move Pointer to Move object containing column and symbol.
 * @return true  If the move is successfully placed.
 * @return false If the column is full or invalid.
 */

bool FourInARow_Board::update_board(Move<char>* move) {
    int col = move->get_y();
    int row = get_available_row(col); // Gravity Logic

    if (row != -1) {
        board[row][col] = move->get_symbol();
        n_moves++;
        return true;
    }
    return false;
}
/**
 * @brief Checks if the given player has four in a row.
 *
 * Checks horizontal, vertical, and diagonal sequences of 4 symbols.
 * Stores winning cells for UI highlighting.
 *
 * @param player Pointer to the player to check.
 * @return true  If the player has won.
 * @return false Otherwise.
 */

bool FourInARow_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    winning_cells.clear();

    // Check Horizontal
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns - 3; c++) {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s && board[r][c + 3] == s) {
                for (int k = 0; k < 4; k++) winning_cells.push_back({ r, c + k });
                return true;
            }
        }
    }
    // Check Vertical
    for (int r = 0; r < rows - 3; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s && board[r + 3][c] == s) {
                for (int k = 0; k < 4; k++) winning_cells.push_back({ r + k, c });
                return true;
            }
        }
    }
    // Check Diagonal (Slope Down)
    for (int r = 0; r < rows - 3; r++) {
        for (int c = 0; c < columns - 3; c++) {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) {
                for (int k = 0; k < 4; k++) winning_cells.push_back({ r + k, c + k });
                return true;
            }
        }
    }
    // Check Diagonal (Slope Up)
    for (int r = 3; r < rows; r++) {
        for (int c = 0; c < columns - 3; c++) {
            if (board[r][c] == s && board[r - 1][c + 1] == s && board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) {
                for (int k = 0; k < 4; k++) winning_cells.push_back({ r - k, c + k });
                return true;
            }
        }
    }
    return false;
}
/**
 * @brief Losing is not separately defined in Four-in-a-Row.
 *
 * @param player Pointer to the player.
 * @return Always returns false.
 */

bool FourInARow_Board::is_lose(Player<char>* player) { return false; }
/**
 * @brief Checks if the board is full and no player has won.
 *
 * @param player Pointer to the current player.
 * @return true  If draw condition is met.
 * @return false Otherwise.
 */


bool FourInARow_Board::is_draw(Player<char>* player) { return (n_moves == rows * columns) && !is_win(player); }
/**
 * @brief Determines if the game has ended (win or draw).
 *
 * @param player Pointer to the current player.
 * @return true  If game is over.
 * @return false Otherwise.
 */

bool FourInARow_Board::game_is_over(Player<char>* player) { return is_win(player) || is_draw(player); }

// ==========================================
// Implementation of FourInARow_UI
// ==========================================
/**
 * @brief Constructs the UI for Four-in-a-Row.
 *
 * Initializes base UI parameters.
 */

FourInARow_UI::FourInARow_UI() : UI<char>(0) {}
/**
 * @brief Creates a Player object for Four-in-a-Row.
 *
 * @param name Player's name.
 * @param symbol Character symbol for the player ('X' or 'O').
 * @param type PlayerType (HUMAN or COMPUTER).
 * @return Pointer to the created Player object.
 */

Player<char>* FourInARow_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}
/**
 * @brief Displays the board without any highlighted winning cells.
 *
 * @param matrix Board matrix to display.
 */

void FourInARow_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    vector<pair<int, int>> empty_winning;
    display_colored_board(matrix, empty_winning);
}
/**
 * @brief Displays the board with colors and highlights winning cells.
 *
 * Highlights:
 * - Winning line cells in green
 * - Player X in red, Player O in blue
 * - Empty cells left blank
 *
 * @param matrix Board matrix to display
 * @param winning_cells Vector of coordinates representing winning cells
 */

void FourInARow_UI::display_colored_board(const vector<vector<char>>& matrix, const vector<pair<int, int>>& winning_cells) const {
    cout << "\n     ";
    for (int j = 0; j < 7; ++j) cout << " " << j << "  ";
    cout << "\n";
    cout << "   " << string(29, '-') << "\n";

    for (int i = 0; i < 6; ++i) {
        cout << " " << i << " |";
        for (int j = 0; j < 7; ++j) {
            char cell = matrix[i][j];
            bool isWinningCell = false;
            for (auto p : winning_cells) {
                if (p.first == i && p.second == j) {
                    isWinningCell = true; break;
                }
            }
            cout << " ";
            if (isWinningCell) cout << GREEN_BG << BOLD << cell << RESET;
            else if (cell == 'X') cout << RED << BOLD << cell << RESET;
            else if (cell == 'O') cout << BLUE << BOLD << cell << RESET;
            else cout << " ";
            cout << " |";
        }
        cout << "\n   " << string(29, '-') << "\n";
    }
    cout << endl;
}
/**
 * @brief Gets the next move from a human or AI player.
 *
 * Human:
 *   - Prompts for column input.
 *
 * AI:
 *   - Chooses the best column using Minimax with alpha-beta pruning.
 *
 * @param player Pointer to the player making the move.
 * @return Pointer to a newly allocated Move object.
 */

Move<char>* FourInARow_UI::get_move(Player<char>* player) {
    int col;
    FourInARow_Board* board = (FourInARow_Board*)player->get_board_ptr();

    if (player->get_type() == PlayerType::HUMAN) {
        while (true) {
            cout << "Player " << BOLD << player->get_name() << RESET << " ("
                << (player->get_symbol() == 'X' ? RED : BLUE) << player->get_symbol() << RESET
                << "), enter column (0-6): ";
            cin >> col;
            if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }

            if (col >= 0 && col < 7 && board->get_available_row(col) != -1) {
                return new Move<char>(0, col, player->get_symbol());
            }
            cout << RED << "Invalid column! Try again." << RESET << "\n";
        }
    }
    else {
        // AI Logic with Alpha-Beta Pruning
        cout << YELLOW << player->get_name() << " is thinking..." << RESET << "\n";

        char cpuSymbol = player->get_symbol();
        char humanSymbol = (cpuSymbol == 'X') ? 'O' : 'X';

        int bestScore = -100000000;
        int bestCol = -1;

        vector<int> validCols;
        for (int c = 0; c < 7; ++c) if (board->get_available_row(c) != -1) validCols.push_back(c);

        // Heuristic: Prefer center column first
        if (board->get_board_matrix()[5][3] == ' ' && board->get_n_moves() == 0) {
            return new Move<char>(0, 3, cpuSymbol);
        }

        for (int c : validCols) {
            FourInARow_Board tempBoard = *board;
            Move<char> tempMove(0, c, cpuSymbol);
            tempBoard.update_board(&tempMove);

            // Call Minimax with very large Alpha/Beta windows
            int score = minimax(tempBoard, 5, false, cpuSymbol, humanSymbol, -100000000, 100000000);
            if (score > bestScore) {
                bestScore = score;
                bestCol = c;
            }
        }
        return new Move<char>(0, bestCol, cpuSymbol);
    }
}

// ------------------------------------------------------------------
// AI Helper Functions
// ------------------------------------------------------------------
/**
 * @brief Evaluates the board heuristically for a given player symbol.
 *
 * Considers:
 * - Center column preference
 * - Number of sequences of length 2, 3, 4
 *
 * @param b Reference to the board
 * @param symbol Symbol of the player
 * @return Integer score representing board favorability for the player
 */

int FourInARow_UI::evaluate_board(FourInARow_Board& b, char symbol) {
    int score = 0;
    vector<vector<char>> matrix = b.get_board_matrix();

    // Center Column Preference: Center pieces have more potential winning lines
    for (int r = 0; r < 6; ++r) if (matrix[r][3] == symbol) score += 4;

    score += count_sequences(matrix, symbol, 4) * 10000;
    score += count_sequences(matrix, symbol, 3) * 100;
    score += count_sequences(matrix, symbol, 2) * 10;
    return score;
}
/**
 * @brief Counts sequences of a given length for a player symbol.
 *
 * Checks horizontal, vertical, and diagonal sequences.
 *
 * @param b Board matrix to evaluate
 * @param symbol Player's symbol
 * @param length Sequence length to count
 * @return Number of sequences found
 */

int FourInARow_UI::count_sequences(const vector<vector<char>>& b, char symbol, int length) {
    int count = 0;
    // Check all directions for sequences of 'length'
    // ... (Horizontal, Vertical, Diagonals) ...
    // Horizontal
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7 - length + 1; c++) {
            int my = 0, empty = 0;
            for (int k = 0; k < length; k++) {
                if (b[r][c + k] == symbol) my++; else if (b[r][c + k] == ' ') empty++;
            }
            if (my == length && empty == 0) count++;
            else if (length < 4 && my == length && empty == (4 - length)) count++;
        }
    }
    // Vertical
    for (int c = 0; c < 7; c++) {
        for (int r = 0; r < 6 - length + 1; r++) {
            int my = 0, empty = 0;
            for (int k = 0; k < length; k++) {
                if (b[r + k][c] == symbol) my++; else if (b[r + k][c] == ' ') empty++;
            }
            if (my == length && empty == 0) count++;
            else if (length < 4 && my == length && empty == (4 - length)) count++;
        }
    }
    // Diagonals
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            int myPiece = 0, empty = 0;
            for (int k = 0; k < length; k++) {
                if (b[r + k][c + k] == symbol) myPiece++; else if (b[r + k][c + k] == ' ') empty++;
            }
            if (myPiece == length && empty == 0) count++;
            else if (length < 4 && myPiece == length && empty == (length - myPiece)) count++;
        }
    }
    for (int r = 0; r < 3; r++) {
        for (int c = 3; c < 7; c++) {
            int myPiece = 0, empty = 0;
            for (int k = 0; k < length; k++) {
                if (b[r + k][c - k] == symbol) myPiece++; else if (b[r + k][c - k] == ' ') empty++;
            }
            if (myPiece == length && empty == 0) count++;
            else if (length < 4 && myPiece == length && empty == (length - myPiece)) count++;
        }
    }
    return count;
}
/**
 * @brief Minimax algorithm with alpha-beta pruning for AI decision.
 *
 * Recursively evaluates moves to a specified depth.
 *
 * @param board Current board state
 * @param depth Maximum depth of recursion
 * @param isMaximizing True if maximizing player, false if minimizing
 * @param cpuSymbol AI player symbol
 * @param humanSymbol Opponent symbol
 * @param alpha Alpha value for pruning
 * @param beta Beta value for pruning
 * @return Score of the board at this branch
 */

int FourInARow_UI::minimax(FourInARow_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol, int alpha, int beta) {
    Player<char> cpu("CPU", cpuSymbol, PlayerType::COMPUTER);
    Player<char> human("Human", humanSymbol, PlayerType::HUMAN);
    cpu.set_board_ptr(&board);
    human.set_board_ptr(&board);

    if (board.is_win(&cpu)) return 100000 + depth;
    if (board.is_win(&human)) return -100000 - depth;
    if (board.is_draw(&cpu) || depth == 0) return evaluate_board(board, cpuSymbol) - evaluate_board(board, humanSymbol);

    if (isMaximizing) {
        int maxEval = -100000000;
        for (int c = 0; c < 7; c++) {
            if (board.get_available_row(c) != -1) {
                FourInARow_Board tempBoard = board;
                Move<char> move(0, c, cpuSymbol);
                tempBoard.update_board(&move);

                int eval = minimax(tempBoard, depth - 1, false, cpuSymbol, humanSymbol, alpha, beta);
                maxEval = max(maxEval, eval);
                alpha = max(alpha, eval);
                // Alpha-Beta Cutoff
                if (beta <= alpha) break;
            }
        }
        return maxEval;
    }
    else {
        int minEval = 100000000;
        for (int c = 0; c < 7; c++) {
            if (board.get_available_row(c) != -1) {
                FourInARow_Board tempBoard = board;
                Move<char> move(0, c, humanSymbol);
                tempBoard.update_board(&move);

                int eval = minimax(tempBoard, depth - 1, true, cpuSymbol, humanSymbol, alpha, beta);
                minEval = min(minEval, eval);
                beta = min(beta, eval);
                // Alpha-Beta Cutoff
                if (beta <= alpha) break;
            }
        }
        return minEval;
    }
}
/**
 * @brief Main game loop for Four-in-a-Row.
 *
 * Prompts the user to select Human vs Human, Human vs AI, or AI vs AI.
 * Sets up players and board, runs the game loop, and cleans up memory.
 */

void playFourInARow() {
    int choice;
    cout << YELLOW << "=== " << BOLD << "Four-in-a-Row (Connect 4)" << RESET << YELLOW << " ===\n" << RESET;
    cout << "1. Human vs Human\n";
    cout << "2. Human vs Smart AI\n";
    cout << "3. Smart AI vs Smart AI\n";
    cout << "Enter choice: ";
    cin >> choice;

    Player<char>** players = new Player<char>*[2];
    FourInARow_Board* board = new FourInARow_Board();
    FourInARow_UI* ui = new FourInARow_UI();

    if (choice == 3) {
        players[0] = new Player<char>("Smart AI 1", 'X', PlayerType::COMPUTER);
        players[1] = new Player<char>("Smart AI 2", 'O', PlayerType::COMPUTER);
    }
    else {
        string name1;
        cout << "Enter Player 1 name: "; cin >> name1;
        players[0] = new Player<char>(name1, 'X', PlayerType::HUMAN);

        if (choice == 2) {
            players[1] = new Player<char>("Smart Computer", 'O', PlayerType::COMPUTER);
        }
        else {
            string name2;
            cout << "Enter Player 2 name: "; cin >> name2;
            players[1] = new Player<char>(name2, 'O', PlayerType::HUMAN);
        }
    }

    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    Player<char>* currPlayer = players[0];
    while (true) {

        cout << YELLOW << "=== Four-in-a-Row ===" << RESET << endl;
        ui->display_colored_board(board->get_board_matrix(), board->winning_cells);

        Move<char>* move = ui->get_move(currPlayer);
        while (!board->update_board(move)) {
            move = ui->get_move(currPlayer);
        }

        if (board->is_win(currPlayer)) {
            cout << GREEN_BG << BOLD << "    GAME OVER!    " << RESET << endl;
            ui->display_colored_board(board->get_board_matrix(), board->winning_cells);
            cout << YELLOW << BOLD << currPlayer->get_name() << " Wins!" << RESET << endl;
            break;
        }
        if (board->is_draw(currPlayer)) {
            ui->display_colored_board(board->get_board_matrix(), board->winning_cells);
            cout << YELLOW << "It's a Draw!" << RESET << endl;
            break;
        }

        currPlayer = (currPlayer == players[0]) ? players[1] : players[0];
    }

    delete board;
    delete ui;
    delete players[0];
    delete players[1];
    delete[] players;

    cout << "\nPress Enter to return to menu...";
    cin.ignore(); cin.get();
}