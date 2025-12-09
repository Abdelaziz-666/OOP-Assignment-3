/**
 * @file TTT_5x5.cpp
 * @brief Implementation of 5x5 Tic-Tac-Toe with AI using Minimax.
 * @details Each player tries to form 3-in-a-row sequences on a 5x5 board.
 *          After 24 moves, the player with more sequences wins.
 */

#include "TTT_5x5.h"
#include <iostream>
#include <climits>
using namespace std;

// ========================================================
//                         BOARD
// ========================================================

/**
 * @brief Constructor for 5x5 board. Initializes all cells as empty.
 */
TTT5x5_Board::TTT5x5_Board() : Board<char>(5, 5) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = ' ';
}

/**
 * @brief Updates the board with a player's move.
 * @param move Pointer to Move object containing coordinates and symbol.
 * @return True if move is valid, false if out-of-bounds or cell occupied.
 */
bool TTT5x5_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    if (x < 0 || x >= 5 || y < 0 || y >= 5) return false;
    if (board[x][y] != ' ') return false;

    board[x][y] = s;
    n_moves++;
    return true;
}

/**
 * @brief Counts the number of 3-in-a-row sequences for a given symbol.
 * @param s Symbol to count sequences for ('X' or 'O').
 * @return Number of sequences of length 3.
 */
int TTT5x5_Board::count_sequences(char s) {
    int cnt = 0;
    // Horizontal, vertical, and both diagonals
    for (int i = 0; i < 5; i++)
        for (int j = 0; j <= 2; j++)
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) cnt++;
    for (int j = 0; j < 5; j++)
        for (int i = 0; i <= 2; i++)
            if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s) cnt++;
    for (int i = 0; i <= 2; i++)
        for (int j = 0; j <= 2; j++)
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) cnt++;
    for (int i = 0; i <= 2; i++)
        for (int j = 2; j < 5; j++)
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s) cnt++;
    return cnt;
}

/**
 * @brief Checks if player p has won.
 * @param p Pointer to player.
 * @return True if player has more sequences than opponent after 24 moves.
 */
bool TTT5x5_Board::is_win(Player<char>* p) {
    if (n_moves < 24) return false;
    char s = p->get_symbol();
    char op = (s == 'X' ? 'O' : 'X');
    return count_sequences(s) > count_sequences(op);
}

/**
 * @brief Checks if player p has lost.
 * @param p Pointer to player.
 * @return True if player has fewer sequences than opponent after 24 moves.
 */
bool TTT5x5_Board::is_lose(Player<char>* p) {
    if (n_moves < 24) return false;
    char s = p->get_symbol();
    char op = (s == 'X' ? 'O' : 'X');
    return count_sequences(s) < count_sequences(op);
}

/**
 * @brief Checks if the game is a draw.
 * @param p Pointer to player.
 * @return True if both players have equal sequences after 24 moves.
 */
bool TTT5x5_Board::is_draw(Player<char>* p) {
    if (n_moves < 24) return false;
    char s = p->get_symbol();
    char op = (s == 'X' ? 'O' : 'X');
    return count_sequences(s) == count_sequences(op);
}

/**
 * @brief Checks if the game is over (24 moves reached).
 * @param p Pointer to player (optional).
 * @return True if all moves played.
 */
bool TTT5x5_Board::game_is_over(Player<char>* p) {
    return n_moves == 24;
}

// ========================================================
//                 AI Helper Functions
// ========================================================

/**
 * @brief Evaluates a board state for AI.
 * @param b Board matrix.
 * @param me Symbol of AI player.
 * @return Score = (my sequences - opponent sequences) * 10.
 */
int evaluate_board(vector<vector<char>>& b, char me) {
    char opp = (me == 'X' ? 'O' : 'X');

    auto score = [&](char s) {
        int cnt = 0;
        // horizontal, vertical, diagonals
        for (int i = 0; i < 5; i++)
            for (int j = 0; j <= 2; j++)
                if (b[i][j] == s && b[i][j + 1] == s && b[i][j + 2] == s) cnt++;
        for (int j = 0; j < 5; j++)
            for (int i = 0; i <= 2; i++)
                if (b[i][j] == s && b[i + 1][j] == s && b[i + 2][j] == s) cnt++;
        for (int i = 0; i <= 2; i++)
            for (int j = 0; j <= 2; j++)
                if (b[i][j] == s && b[i + 1][j + 1] == s && b[i + 2][j + 2] == s) cnt++;
        for (int i = 0; i <= 2; i++)
            for (int j = 2; j < 5; j++)
                if (b[i][j] == s && b[i + 1][j - 1] == s && b[i + 2][j - 2] == s) cnt++;
        return cnt;
        };

    return score(me) * 10 - score(opp) * 10;
}

/**
 * @brief Minimax algorithm for smart AI.
 * @param b Board matrix.
 * @param depth Recursion depth.
 * @param maximizing True if maximizing player.
 * @param me AI symbol.
 * @return Best score achievable.
 */
int minimax(vector<vector<char>>& b, int depth, bool maximizing, char me) {
    if (depth == 0)
        return evaluate_board(b, me);

    char opp = (me == 'X' ? 'O' : 'X');
    char cur = maximizing ? me : opp;

    int best = maximizing ? INT_MIN : INT_MAX;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (b[i][j] == ' ') {
                b[i][j] = cur;
                int val = minimax(b, depth - 1, !maximizing, me);
                b[i][j] = ' ';
                if (maximizing) best = max(best, val);
                else best = min(best, val);
            }
        }
    }

    return best;
}

// ========================================================
//                          UI
// ========================================================

/**
 * @brief Constructor for UI.
 */
TTT5x5_UI::TTT5x5_UI() : UI(3) {
    srand(time(NULL));
}

/**
 * @brief Creates a player (human or AI).
 */
Player<char>* TTT5x5_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Gets move from human or smart AI.
 * @param p Pointer to current player.
 * @return Move pointer containing chosen coordinates and symbol.
 */
Move<char>* TTT5x5_UI::get_move(Player<char>* p) {
    int x, y;

    if (p->get_type() == PlayerType::COMPUTER) {
        auto b = p->get_board_ptr()->get_board_matrix();
        int bestScore = INT_MIN;
        int bestX = -1, bestY = -1;

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (b[i][j] == ' ') {
                    b[i][j] = p->get_symbol();
                    int sc = minimax(b, 4, false, p->get_symbol());
                    b[i][j] = ' ';
                    if (sc > bestScore) {
                        bestScore = sc;
                        bestX = i;
                        bestY = j;
                    }
                }
            }
        }

        cout << p->get_name() << " (Smart AI) chooses: " << bestX << " " << bestY << endl;
        return new Move<char>(bestX, bestY, p->get_symbol());
    }

    cout << p->get_name() << " (" << p->get_symbol() << ") enter row and column: ";
    cin >> x >> y;
    return new Move<char>(x, y, p->get_symbol());
}

// ========================================================
//                        Runner
// ========================================================

/**
 * @brief Main game loop for 5x5 Tic-Tac-Toe.
 */
void playTTT5x5() {
    TTT5x5_Board* board = new TTT5x5_Board();
    TTT5x5_UI* ui = new TTT5x5_UI();
    Player<char>** players = ui->setup_players();
    GameManager<char> game(board, players, ui);
    game.run();
}
