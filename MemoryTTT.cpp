#include "MemoryTTT.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// ====== MemoryBoard ======

/**
 * @brief Constructor: Initializes the visible and hidden boards.
 */
MemoryBoard::MemoryBoard() : Board<char>(3, 3) {
    board.assign(3, vector<char>(3, '-'));
    hidden_board.assign(3, vector<char>(3, '-'));
}

/**
 * @brief Updates the board with the player's move.
 * @param move Pointer to the Move object.
 * @return True if the move is valid, false otherwise.
 */
bool MemoryBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3) return false;
    if (hidden_board[x][y] != '-') return false;

    hidden_board[x][y] = s;
    wcout.imbue(locale(""));
    board[x][y] = L'\u20E0';  // Hide the mark
    n_moves++;
    return true;
}

/**
 * @brief Checks if the player has won.
 * @param player Pointer to the player.
 * @return True if player has a 3-in-a-row in hidden board.
 */
bool MemoryBoard::is_win(Player<char>* player) {
    char s = player->get_symbol();
    // Check rows
    for (int i = 0; i < 3; i++)
        if (hidden_board[i][0] == s && hidden_board[i][1] == s && hidden_board[i][2] == s)
            return true;
    // Check columns
    for (int j = 0; j < 3; j++)
        if (hidden_board[0][j] == s && hidden_board[1][j] == s && hidden_board[2][j] == s)
            return true;
    // Check diagonals
    if (hidden_board[0][0] == s && hidden_board[1][1] == s && hidden_board[2][2] == s)
        return true;
    if (hidden_board[0][2] == s && hidden_board[1][1] == s && hidden_board[2][0] == s)
        return true;

    return false;
}

/**
 * @brief Checks if the player has lost (unused in this variant).
 * @param player Pointer to the player.
 * @return Always false for Memory TTT.
 */
bool MemoryBoard::is_lose(Player<char>* player) {
    return false;
}

/**
 * @brief Checks for a draw condition.
 * @param player Pointer to the player.
 * @return True if all cells filled and no winner.
 */
bool MemoryBoard::is_draw(Player<char>* player) {
    return n_moves == 9 && !is_win(player);
}

/**
 * @brief Checks if the game is over.
 * @param player Pointer to the player.
 * @return True if game is won or drawn.
 */
bool MemoryBoard::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// ====== MemoryUI ======

/**
 * @brief Constructor: Sets up the UI for Memory Tic-Tac-Toe.
 * @param cell_width Width of each cell in display.
 */
MemoryUI::MemoryUI(int cell_width) : UI<char>(cell_width) {}

/**
 * @brief Gets the next move from a player.
 * @param player Pointer to the player.
 * @return Pointer to the Move object.
 */
Move<char>* MemoryUI::get_move(Player<char>* player) {
    int x, y;
    char s = player->get_symbol();

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s turn (" << s << ").\n";
        cout << "Enter row(0-2), col(0-2): ";
        cin >> x >> y;
    }
    else { // COMPUTER move
        auto matrix = player->get_board_ptr()->get_board_matrix();
        vector<pair<int, int>> empty_cells;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (matrix[i][j] == '-') empty_cells.push_back({ i,j });
        if (empty_cells.empty()) return nullptr;
        int idx = rand() % empty_cells.size();
        x = empty_cells[idx].first;
        y = empty_cells[idx].second;
        cout << player->get_name() << " (Computer) chooses: " << s << " at (" << x << "," << y << ")\n";
    }

    return new Move<char>(x, y, s);
}

/**
 * @brief Creates a player object.
 * @param name Player name.
 * @param symbol Player symbol ('X' or 'O').
 * @param type Human or Computer.
 * @return Pointer to the created Player object.
 */
Player<char>* MemoryUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Sets up the two players and assigns them a shared board.
 * @return Array of two Player pointers.
 */
Player<char>** MemoryUI::setup_players() {
    Player<char>** players = new Player<char>*[2];

    string name;
    int choice;

    cout << "Player 1:\nEnter name: ";
    cin >> name;
    cout << "Choose type: 1.Human 2.Computer: ";
    cin >> choice;
    PlayerType type1 = (choice == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN);
    players[0] = create_player(name, 'X', type1);

    cout << "Player 2:\nEnter name: ";
    cin >> name;
    cout << "Choose type: 1.Human 2.Computer: ";
    cin >> choice;
    PlayerType type2 = (choice == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN);
    players[1] = create_player(name, 'O', type2);

    MemoryBoard* board = new MemoryBoard();
    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    return players;
}

/**
 * @brief Runs the Memory Tic-Tac-Toe game.
 */
void playMemoryTTT() {
    srand(time(0));
    MemoryUI* ui = new MemoryUI();
    MemoryBoard* board = new MemoryBoard();

    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();

    // Cleanup memory
    delete players[0];
    delete players[1];
    delete[] players;
    delete board;
    delete ui;
}
