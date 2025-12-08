/**
 * @file ObstaclesTTT.cpp
 * @brief Implementation of the Obstacles Tic-Tac-Toe game.
 *
 * This variant is played on a 6x6 grid. The winning condition is getting
 * 4 consecutive symbols. The unique twist is that every few moves,
 * the computer randomly places "obstacles" on the board to block players.
 */

 /**
  * @mainpage Obstacles Tic-Tac-Toe Documentation
  *
  * @section intro_sec Introduction
  * Obstacles Tic-Tac-Toe is a dynamic variant of the classic game.
  *
  * @section rules_sec Rules
  * - **Grid**: 6x6.
  * - **Winning Condition**: 4 symbols in a row (Horizontal, Vertical, or Diagonal).
  * - **Obstacles**: Every **2 moves**, the game randomly places **2 obstacles** ('#')
  * on empty cells. These cells cannot be used by players.
  * - **AI**: The computer player makes random legal moves.
  */

#include "ObstaclesTTT.h"
#include <cstdlib>
#include <ctime>
#include <limits> // Added for numeric_limits

using namespace std;

// ==================== Symbols ====================

/** @brief Symbol representing an empty cell. */
const char ObstaclesTTT_Board::empty_symbol = '.';

/** @brief Symbol representing an obstacle (blocked cell). */
const char ObstaclesTTT_Board::obstacle_symbol = '#';

// ==================== ObstaclesTTT_Board ====================

/**
 * @brief Constructs the 6x6 Obstacles Board.
 *
 * Initializes the grid with dots (empty symbols) and seeds the
 * random number generator for obstacle placement.
 */
ObstaclesTTT_Board::ObstaclesTTT_Board() : Board<char>(6, 6) {
    // Initialize all cells as empty
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = empty_symbol;

    // Seed random generator for obstacle placement and AI moves
    srand(static_cast<unsigned int>(time(nullptr)));
}

/**
 * @brief Checks if coordinates are valid.
 * @param x Row index.
 * @param y Column index.
 * @return true If (x,y) is within the 6x6 grid.
 */
bool ObstaclesTTT_Board::in_bounds(int x, int y) const {
    return x >= 0 && x < rows && y >= 0 && y < columns;
}

/**
 * @brief Checks if the board has any space left.
 * @return true If there is at least one '.' cell.
 */
bool ObstaclesTTT_Board::has_empty_cell() const {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == empty_symbol) return true;
    return false;
}

/**
 * @brief Updates the board with a player's move and potentially adds obstacles.
 *
 * 1. Validates the move (bounds and vacancy).
 * 2. Places the player's symbol.
 * 3. **Game Rule**: If the total number of moves is even, it calls `add_obstacles(2)`
 * to place random blocks on the board.
 *
 * @param move Pointer to the move object.
 * @return true If the move was successful.
 */
bool ObstaclesTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    // Validate move
    if (!in_bounds(x, y)) return false;
    if (board[x][y] != empty_symbol) return false; // cannot place on obstacle or occupied

    // Place the symbol
    board[x][y] = s;
    n_moves++;

    // Every 2 moves, add 2 random obstacles to make the game harder
    if (n_moves % 2 == 0) {
        add_obstacles(2);
    }

    return true;
}

/**
 * @brief Randomly places obstacles on the board.
 *
 * Attempts to place `count` obstacles at random empty positions.
 * If random placement fails repeatedly (due to a crowded board),
 * it switches to a linear search to ensure obstacles are placed if possible.
 *
 * @param count Number of obstacles to add.
 */
void ObstaclesTTT_Board::add_obstacles(int count) {
    if (count <= 0) return;

    // Count empty cells available
    int available = 0;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == empty_symbol) ++available;

    if (available == 0) return;

    int to_add = min(count, available);
    int attempts = 0;
    int added = 0;

    // Try random placements up to a limit
    while (added < to_add && attempts < rows * columns * 5) {
        int r = rand() % rows;
        int c = rand() % columns;
        if (board[r][c] == empty_symbol) {
            board[r][c] = obstacle_symbol;
            added++;
        }
        attempts++;
    }

    // Fallback: fill sequentially if random placement didn't add enough
    if (added < to_add) {
        for (int i = 0; i < rows && added < to_add; ++i)
            for (int j = 0; j < columns && added < to_add; ++j)
                if (board[i][j] == empty_symbol) {
                    board[i][j] = obstacle_symbol;
                    added++;
                }
    }
}

/**
 * @brief Checks for a win condition (4 in a row).
 *
 * Scans the board for 4 consecutive identical symbols in:
 * - Horizontal rows.
 * - Vertical columns.
 * - Diagonals (Main and Anti).
 *
 * @param player The player to check.
 * @return true If the player has 4 connected symbols.
 */
bool ObstaclesTTT_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();

    // Horizontal
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s && board[r][c + 3] == s)
                return true;

    // Vertical
    for (int c = 0; c < columns; ++c)
        for (int r = 0; r <= rows - 4; ++r)
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s && board[r + 3][c] == s)
                return true;

    // Diagonal down-right
    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s && board[r + 3][c + 3] == s)
                return true;

    // Diagonal down-left
    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 3; c < columns; ++c)
            if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s && board[r + 3][c - 3] == s)
                return true;

    return false;
}

/**
 * @brief Checks if the player loses.
 * @return Always false (Win-based logic).
 */
bool ObstaclesTTT_Board::is_lose(Player<char>* player) {
    return false;
}

/**
 * @brief Checks for a draw.
 * @return true If no empty cells (dots) remain on the board.
 */
bool ObstaclesTTT_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == empty_symbol) return false;
    return true;
}

/**
 * @brief Checks if the game is over.
 * @return true if Win or Draw.
 */
bool ObstaclesTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// ==================== ObstaclesTTT_UI ====================

/**
 * @brief Constructs the UI with the game title.
 */
ObstaclesTTT_UI::ObstaclesTTT_UI() : UI<char>("Welcome to Obstacles Tic-Tac-Toe (6x6)", 3) {}

/**
 * @brief Gets the next move.
 *
 * - **Human**: Prompts for coordinates (0-5), validates input format, bounds, and cell availability.
 * - **Computer**: Uses a **Random Strategy**. It collects all empty cells and picks one at random.
 *
 * @param player The current player.
 * @return Move<char>* The chosen move.
 */
Move<char>* ObstaclesTTT_UI::get_move(Player<char>* player) {
    int x = -1, y = -1;

    if (player->get_type() == PlayerType::HUMAN) {
        // Loop until valid human input
        while (true) {
            cout << player->get_name() << " (" << player->get_symbol() << ") enter row and column (0-5): ";
            if (!(cin >> x >> y)) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Try again.\n";
                continue;
            }
            if (x < 0 || x >= 6 || y < 0 || y >= 6) {
                cout << "Out of range. Try again.\n";
                continue;
            }
            auto b = player->get_board_ptr()->get_board_matrix();
            if (b[x][y] != ObstaclesTTT_Board::empty_symbol) {
                cout << "Cell not empty. Choose another.\n";
                continue;
            }
            break;
        }
        return new Move<char>(x, y, player->get_symbol());
    }
    else {
        // COMPUTER: pick a random empty cell
        auto b = player->get_board_ptr()->get_board_matrix();
        vector<pair<int, int>> empties;
        for (int i = 0; i < 6; ++i)
            for (int j = 0; j < 6; ++j)
                if (b[i][j] == ObstaclesTTT_Board::empty_symbol)
                    empties.emplace_back(i, j);

        if (empties.empty()) {
            // no moves left, return invalid move (will be rejected)
            return new Move<char>(-1, -1, player->get_symbol());
        }

        int idx = rand() % static_cast<int>(empties.size());
        int rx = empties[idx].first;
        int ry = empties[idx].second;
        cout << player->get_name() << " (" << player->get_symbol() << ") plays " << rx << "," << ry << endl;
        return new Move<char>(rx, ry, player->get_symbol());
    }
}

/**
 * @brief Creates a new player.
 */
Player<char>* ObstaclesTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// ==================== playObstaclesTTT ====================

/**
 * @brief Main function to run the Obstacles Tic-Tac-Toe game.
 *
 * Initializes the board, players, and UI, then runs the game manager.
 */
void playObstaclesTTT() {
    ObstaclesTTT_UI* ui = new ObstaclesTTT_UI();
    ObstaclesTTT_Board* board = new ObstaclesTTT_Board();

    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();

    // Clean up memory
    delete players[0];
    delete players[1];
    delete[] players;
    delete board;
    delete ui;
}