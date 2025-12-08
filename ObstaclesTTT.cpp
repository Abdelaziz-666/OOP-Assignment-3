// ObstaclesTTT.cpp
#include "ObstaclesTTT.h"
#include <cstdlib>
#include <ctime>
#include <limits>

// ==================== Symbols ====================
// Empty cells and obstacles
const char ObstaclesTTT_Board::empty_symbol = '.';
const char ObstaclesTTT_Board::obstacle_symbol = '#';

// ==================== ObstaclesTTT_Board ====================
// Custom 6x6 Tic-Tac-Toe board with obstacles
ObstaclesTTT_Board::ObstaclesTTT_Board() : Board<char>(6, 6) {
    // Initialize all cells as empty
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = empty_symbol;

    // Seed random generator for obstacle placement and AI moves
    srand(static_cast<unsigned int>(time(nullptr)));
}

// Check if given coordinates are within the board
bool ObstaclesTTT_Board::in_bounds(int x, int y) const {
    return x >= 0 && x < rows && y >= 0 && y < columns;
}

// Check if there is at least one empty cell on the board
bool ObstaclesTTT_Board::has_empty_cell() const {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == empty_symbol) return true;
    return false;
}

// Place a move on the board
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

// Add a certain number of obstacles randomly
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

// Check if player has 4 in a row (horizontal, vertical, or diagonal)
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

// Not used in this game
bool ObstaclesTTT_Board::is_lose(Player<char>* player) {
    return false;
}

// Check if the board is full (including obstacles) and no winner
bool ObstaclesTTT_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == empty_symbol) return false;
    return true;
}

// Game over if win or draw
bool ObstaclesTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// ==================== ObstaclesTTT_UI ====================
// Handles player input and AI for Obstacles Tic-Tac-Toe
ObstaclesTTT_UI::ObstaclesTTT_UI() : UI<char>("Welcome to Obstacles Tic-Tac-Toe (6x6)", 3) {}

// Get next move: human input or computer random move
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

// Create a new player (human or computer)
Player<char>* ObstaclesTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// ==================== playObstaclesTTT ====================
// Setup and run the game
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
