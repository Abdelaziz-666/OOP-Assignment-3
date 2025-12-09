/**
 * @file InfinityTTT.cpp
 * @brief Implementation of Infinity Tic-Tac-Toe game logic and UI.
 *
 * This file contains the core mechanics for the Infinity Tic-Tac-Toe variant,
 * where each player has a maximum of 3 pieces. When a 4th piece is placed,
 * the oldest piece disappears (FIFO logic). The file implements the Board,
 * UI, AI, and the main game loop.
 */

#include "InfinityTTT.h"
#include <iostream>
#include <algorithm> // max, min
#include <iomanip>

using namespace std;



/**
 * @brief Constructs an Infinity Tic-Tac-Toe board.
 *
 * Initializes a 3x3 board filled with empty spaces (' ').
 * Also prepares internal tracking for moves of X and O players.
 */


InfinityTTT_Board::InfinityTTT_Board() : Board<char>(3, 3) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = ' ';
        }
    }
}

/**
 * @brief Destroys the InfinityTTT_Board object.
 *
 * Cleans up resources (if any). Currently no dynamic memory allocated inside.
 */

InfinityTTT_Board::~InfinityTTT_Board() {}
/**
 * @brief Places a move on the board, applying Infinity rules (max 3 pieces).
 *
 * - Validates row and column bounds and ensures the cell is empty.
 * - If the player already has 3 pieces, removes the oldest one (FIFO).
 * - Updates board and move counters.
 *
 * @param move Pointer to the Move object containing row, column, and symbol.
 * @return true  If the move was successfully placed.
 * @return false If move is invalid (out of bounds or cell occupied).
 */

bool InfinityTTT_Board::update_board(Move<char>* move) {
    int r = move->get_x();
    int c = move->get_y();
    char s = move->get_symbol();

    // Validate coordinates and cell availability
    if (r < 0 || r >= rows || c < 0 || c >= columns || board[r][c] != ' ') {
        return false;
    }

    // FIFO Logic: Remove oldest piece if count >= 3
    if (s == 'X' || s == 'x') {
        if (x_moves.size() >= 3) {
            pair<int, int> old = x_moves.front();
            x_moves.pop_front();
            board[old.first][old.second] = ' ';
        }
        x_moves.push_back({ r, c });
    }
    else {
        if (o_moves.size() >= 3) {
            pair<int, int> old = o_moves.front();
            o_moves.pop_front();
            board[old.first][old.second] = ' ';
        }
        o_moves.push_back({ r, c });
    }

    board[r][c] = s;
    n_moves++;
    return true;
}
/**
 * @brief Returns the coordinates of the player's oldest piece (if maxed out).
 *
 * @param symbol Player's symbol ('X' or 'O').
 * @return std::pair<int,int> Coordinates of the piece to disappear,
 *         or {-1,-1} if no piece should disappear yet.
 */

pair<int, int> InfinityTTT_Board::get_next_to_disappear(char symbol) {
    if ((symbol == 'X' || symbol == 'x') && x_moves.size() >= 3) return x_moves.front();
    if ((symbol == 'O' || symbol == 'o') && o_moves.size() >= 3) return o_moves.front();
    return { -1, -1 };
}
/**
 * @brief Checks whether the given player has won the game.
 *
 * Scans all rows, columns, and diagonals for 3 consecutive symbols
 * belonging to the player. Stores winning cells for UI highlighting.
 *
 * @param player Pointer to the player to check for victory.
 * @return true  If player has a winning line.
 * @return false Otherwise.
 */

bool InfinityTTT_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    winning_cells.clear();

    // Check Rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            winning_cells = { {i,0}, {i,1}, {i,2} };
            return true;
        }
    }
    // Check Columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            winning_cells = { {0,i}, {1,i}, {2,i} };
            return true;
        }
    }
    // Check Diagonals
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        winning_cells = { {0,0}, {1,1}, {2,2} };
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        winning_cells = { {0,2}, {1,1}, {2,0} };
        return true;
    }

    return false;
}
/**
 * @brief Infinity Tic-Tac-Toe does not implement losing separately.
 *
 * @param player Pointer to the player.
 * @return Always returns false.
 */

bool InfinityTTT_Board::is_lose(Player<char>* player) { return false; }
/**
 * @brief Draws are impossible in Infinity Tic-Tac-Toe by filling the board.
 *
 * @param player Pointer to the player.
 * @return Always returns false.
 */

bool InfinityTTT_Board::is_draw(Player<char>* player) {
    // Draws are impossible in this variant by filling the board
    return false;
}
/**
 * @brief Checks whether the game is over.
 *
 * In Infinity Tic-Tac-Toe, game ends only if a player wins.
 *
 * @param player Pointer to the current player.
 * @return true  If a player has won.
 * @return false Otherwise.
 */

bool InfinityTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player);
}

// ==========================================
// Implementation of InfinityTTT_UI
// ==========================================
/**
 * @brief Constructs a UI for Infinity Tic-Tac-Toe.
 *
 * Initializes base UI with 3 rows.
 */

InfinityTTT_UI::InfinityTTT_UI() : UI<char>(3) {}
/**
 * @brief Creates a Player object for Infinity Tic-Tac-Toe.
 *
 * @param name Player name.
 * @param symbol Character representing the player ('X' or 'O').
 * @param type PlayerType (HUMAN or COMPUTER).
 * @return Pointer to the created Player object.
 */

Player<char>* InfinityTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}
/**
 * @brief Displays the current board with colors for pieces.
 *
 * Highlights:
 * - Winning line cells in green.
 * - Player X in red, Player O in blue.
 * - Pieces that will disappear in gray.
 *
 * @param b Reference to InfinityTTT_Board.
 * @param currentSymbol Symbol of the current player.
 */

void InfinityTTT_UI::display_colored_board(InfinityTTT_Board& b, char currentSymbol) {
    vector<vector<char>> matrix = b.get_board_matrix();
    pair<int, int> to_fade = b.get_next_to_disappear(currentSymbol);

    cout << "\n";
    cout << "     0   1   2\n";
    cout << "   -------------\n";

    for (int i = 0; i < 3; ++i) {
        cout << " " << i << " |";
        for (int j = 0; j < 3; ++j) {
            char cell = matrix[i][j];

            bool isWin = false;
            for (auto p : b.winning_cells) if (p.first == i && p.second == j) isWin = true;

            bool isFading = (i == to_fade.first && j == to_fade.second);

            if (isWin) {
                cout << " " << GREEN_BG << BOLD << cell << RESET << " |";
            }
            else if (isFading) {
                cout << " " << GRAY << cell << RESET << " |";
            }
            else if (cell == 'X') {
                cout << " " << RED << BOLD << cell << RESET << " |";
            }
            else if (cell == 'O') {
                cout << " " << BLUE << BOLD << cell << RESET << " |";
            }
            else {
                cout << "   |";
            }
        }
        cout << "\n   -------------\n";
    }

    if (to_fade.first != -1) {
        cout << "\n" << YELLOW << "Warning: The piece marked in "
            << GRAY << "GRAY" << YELLOW
            << " will disappear on your next move!" << RESET << "\n";
    }
}
/**
 * @brief Gets the next move from the player (human or AI).
 *
 * For human:
 *   - Prompts for row and column input.
 *
 * For AI:
 *   - Uses minimax algorithm to select the optimal move.
 *
 * @param player Pointer to the player making the move.
 * @return Pointer to a newly allocated Move object.
 */

Move<char>* InfinityTTT_UI::get_move(Player<char>* player) {
    InfinityTTT_Board* board = (InfinityTTT_Board*)player->get_board_ptr();

    if (player->get_type() == PlayerType::HUMAN) {
        int r, c;
        while (true) {
            cout << "Player " << BOLD << player->get_name() << RESET
                << " (" << (player->get_symbol() == 'X' ? RED : BLUE) << player->get_symbol() << RESET
                << "), enter row and column (e.g., 1 1): ";
            cin >> r >> c;

            if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }

            if (r >= 0 && r < 3 && c >= 0 && c < 3 && board->get_board_matrix()[r][c] == ' ') {
                return new Move<char>(r, c, player->get_symbol());
            }
            cout << RED << "Invalid move! Cell busy or out of range." << RESET << "\n";
        }
    }
    else {
        cout << YELLOW << player->get_name() << " is thinking..." << RESET << "\n";

        char cpuSymbol = player->get_symbol();
        char humanSymbol = (cpuSymbol == 'X') ? 'O' : 'X';

        int bestScore = -1000000;
        Move<char>* bestMove = nullptr;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board->get_board_matrix()[i][j] == ' ') {
                    InfinityTTT_Board simBoard = *board;
                    Move<char> m(i, j, cpuSymbol);
                    simBoard.update_board(&m);

                    int score = minimax(simBoard, 6, false, cpuSymbol, humanSymbol);
                    if (score > bestScore) {
                        bestScore = score;
                        if (bestMove) delete bestMove;
                        bestMove = new Move<char>(i, j, cpuSymbol);
                    }
                }
            }
        }

        if (bestMove == nullptr) {
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (board->get_board_matrix()[i][j] == ' ')
                        return new Move<char>(i, j, cpuSymbol);
        }

        return bestMove;
    }
}
/**
 * @brief Evaluates the board state for a given symbol.
 *
 * Currently returns 0 (used as placeholder for AI evaluation).
 *
 * @param board Reference to the board.
 * @param symbol Symbol to evaluate for.
 * @return Evaluation score (int).
 */

int InfinityTTT_UI::evaluate_board(InfinityTTT_Board& board, char symbol) { return 0; }
/**
 * @brief Implements minimax algorithm for AI decision making.
 *
 * Recursively evaluates moves to a certain depth and returns the best score.
 *
 * @param board Current board state.
 * @param depth Maximum depth to search.
 * @param isMaximizing True if AI is maximizing player, false for opponent.
 * @param cpuSymbol Symbol of AI player.
 * @param humanSymbol Symbol of human player.
 * @return Score of the board for the current recursion.
 */

int InfinityTTT_UI::minimax(InfinityTTT_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol) {
    Player<char> cpu("CPU", cpuSymbol, PlayerType::COMPUTER);
    Player<char> human("Human", humanSymbol, PlayerType::HUMAN);

    cpu.set_board_ptr(&board);
    human.set_board_ptr(&board);

    if (board.is_win(&cpu)) return 100 + depth;
    if (board.is_win(&human)) return -100 - depth;
    if (depth == 0) return 0;

    if (isMaximizing) {
        int maxEval = -1000000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.get_board_matrix()[i][j] == ' ') {
                    InfinityTTT_Board temp = board;
                    Move<char> m(i, j, cpuSymbol);
                    temp.update_board(&m);

                    int eval = minimax(temp, depth - 1, false, cpuSymbol, humanSymbol);
                    maxEval = max(maxEval, eval);
                }
            }
        }
        return (maxEval == -1000000) ? 0 : maxEval;
    }
    else {
        int minEval = 1000000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.get_board_matrix()[i][j] == ' ') {
                    InfinityTTT_Board temp = board;
                    Move<char> m(i, j, humanSymbol);
                    temp.update_board(&m);

                    int eval = minimax(temp, depth - 1, true, cpuSymbol, humanSymbol);
                    minEval = min(minEval, eval);
                }
            }
        }
        return (minEval == 1000000) ? 0 : minEval;
    }
}

// ==========================================
// Main Game Loop
// ==========================================

/**
 * @brief Runs the main game loop for Infinity Tic-Tac-Toe.
 *
 * - Prompts user to select Human vs Human, Human vs AI, or AI vs AI.
 * - Sets up players and board.
 * - Executes game loop until a player wins.
 * - Cleans up all dynamically allocated memory.
 */

void playInfinityTTT() {
    int choice;
    cout << CYAN << "=== " << BOLD << "Infinity Tic-Tac-Toe" << RESET << CYAN << " ===\n" << RESET;
    cout << "Each player has max 3 pieces.\nOn the 4th move, your oldest piece disappears!\n\n";
    cout << "1. Human vs Human\n";
    cout << "2. Human vs Smart AI\n";
    cout << "3. Smart AI vs Smart AI\n";
    cout << "Enter choice: ";
    cin >> choice;

    Player<char>** players = new Player<char>*[2];
    InfinityTTT_Board* board = new InfinityTTT_Board();
    InfinityTTT_UI* ui = new InfinityTTT_UI();

    if (choice == 3) {
        players[0] = new Player<char>("Smart AI 1", 'X', PlayerType::COMPUTER);
        players[1] = new Player<char>("Smart AI 2", 'O', PlayerType::COMPUTER);
    }
    else {
        string name1;
        cout << "Enter Player 1 name (X): "; cin >> name1;
        players[0] = new Player<char>(name1, 'X', PlayerType::HUMAN);

        if (choice == 2) {
            players[1] = new Player<char>("Infinity AI", 'O', PlayerType::COMPUTER);
        }
        else {
            string name2;
            cout << "Enter Player 2 name (O): "; cin >> name2;
            players[1] = new Player<char>(name2, 'O', PlayerType::HUMAN);
        }
    }

    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    Player<char>* currPlayer = players[0];

    while (true) {
        cout << CYAN << "=== Infinity Tic-Tac-Toe ===" << RESET << endl;

        ui->display_colored_board(*board, currPlayer->get_symbol());

        Move<char>* move = ui->get_move(currPlayer);
        while (!board->update_board(move)) {
            move = ui->get_move(currPlayer);
        }

        if (board->is_win(currPlayer)) {
            cout << GREEN_BG << BOLD << "    GAME OVER!    " << RESET << endl;
            ui->display_colored_board(*board, ' ');
            cout << YELLOW << BOLD << currPlayer->get_name() << " Wins!" << RESET << endl;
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