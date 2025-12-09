#include "WordTTT.h"
#include <iostream>
#include <ctime>

using namespace std;

/**
 * @file WordTTT.cpp
 * @brief Implementation of the Word Tic-Tac-Toe game, including board logic,
 *        dictionary loading, win checking, AI move generation, and UI handling.
 *
 * This file contains the core logic for the Word-based Tic-Tac-Toe variant,
 * where players place letters on a 3x3 board and attempt to form valid
 * 3-letter dictionary words in rows, columns, or diagonals.
 */


 /**
  * @brief Loads all 3-letter words from a dictionary file into a set.
  *
  * This function opens the specified dictionary file, reads all words,
  * converts them to uppercase, and stores only 3-letter words inside
  * the internal `dictionary` set for fast lookup (O(log n)).
  *
  * @param filename Path to the dictionary file.
  */

void WordBoard::load_dictionary(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cerr << "Error: Could not open dictionary file.\n";
        return;
    }
    string word;
    while (fin >> word) {
        if (word.length() == 3) {
            transform(word.begin(), word.end(), word.begin(), ::toupper); // convert to uppercase
            dictionary.insert(word);
        }
    }
    fin.close();
}

/**
 * @brief Attempts to place a letter on the board at a specific position.
 *
 * The function ensures the coordinates are within bounds (0–2)
 * and that the cell is empty before placing the letter.
 *
 * @param move Pointer to a Move object containing (x,y) and the letter.
 * @return true  If the move is valid and the letter was placed.
 * @return false If the move is out of bounds or cell already occupied.
 */

bool WordBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char c = move->get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3) return false; // bounds check
    if (board[x][y] != '-') return false;                  // already occupied

    board[x][y] = c;                                      // place letter
    return true;
}

/**
 * @brief Checks whether a valid 3-letter dictionary word exists on the board.
 *
 * The function scans all rows, all columns, and both diagonals.
 * If any 3-letter sequence matches an entry in the loaded dictionary,
 * the player is considered to have won.
 *
 * @param player Pointer to the current player (not used directly here).
 * @return true  If any row/column/diagonal forms a valid word.
 * @return false Otherwise.
 */

bool WordBoard::is_win(Player<char>* player) {
    for (int i = 0; i < 3; i++) {
        string row = "", col = "";
        for (int j = 0; j < 3; j++) {
            row += board[i][j];
            col += board[j][i];
        }
        if (dictionary.count(row) || dictionary.count(col))
            return true;
    }

    string diag1 = "", diag2 = "";
    for (int i = 0; i < 3; i++) {
        diag1 += board[i][i];
        diag2 += board[i][2 - i];
    }
    if (dictionary.count(diag1) || dictionary.count(diag2))
        return true;

    return false;
}

/**
 * @brief Determines whether the game ended in a draw.
 *
 * A draw occurs when the board is completely full and no player has won.
 *
 * @param player Unused parameter (kept for compatibility).
 * @return true  If all cells are filled and no winner exists.
 * @return false If at least one empty cell remains.
 */

bool WordBoard::is_draw(Player<char>*) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '-') return false;
    return true;
}

/**
 * @brief Checks whether the game is over due to win or draw.
 *
 * @param player Pointer to the current player.
 * @return true If either player has won or if the board is full (draw).
 */
bool WordBoard::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}


/**
 * @brief Gets the next move for a player (human or computer).
 *
 * For HUMAN players:
 *   - Prompts user to enter (row, col, letter).
 *
 * For COMPUTER players (Smart AI):
 *   - Simulates placing letters 'A' to 'Z' on all empty cells.
 *   - Uses a scoring heuristic:
 *       +10 if AI is one move away from forming a word.
 *        +5 if opponent is one move away (block).
 *   - Selects the move with highest score.
 *
 * @param player Pointer to the player making the move.
 * @return Pointer to a newly allocated Move object representing the chosen move.
 */

Move<char>* WordUI::get_move(Player<char>* player) {
    int x, y;
    char c;

    auto boardPtr = static_cast<WordBoard*>(player->get_board_ptr());
    auto b = boardPtr->get_board_matrix();

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s turn.\n";
        cout << "Enter row(0-2), col(0-2), letter(A-Z): ";
        cin >> x >> y >> c;
        c = toupper(c); // convert to uppercase
        return new Move<char>(x, y, c);
    }

    // ====================================================
    //                  SMART AI MOVE
    // ====================================================
    int bestScore = -1;
    int bestX = -1, bestY = -1;
    char bestC = 'A';
    char me = player->get_symbol();
    char opp = (me == '1' ? '2' : '1');

    auto evaluate = [&](vector<vector<char>>& mat, char symbol) {
        int score = 0;

        for (int i = 0; i < 3; i++) {
            int s = 0, o = 0, e = 0;
            for (int j = 0; j < 3; j++) {
                if (mat[i][j] == symbol) s++;
                else if (mat[i][j] == opp) o++;
                else e++;
            }
            if (s == 2 && e == 1) score += 10;
            if (o == 2 && e == 1) score += 5;
        }


        for (int j = 0; j < 3; j++) {
            int s = 0, o = 0, e = 0;
            for (int i = 0; i < 3; i++) {
                if (mat[i][j] == symbol) s++;
                else if (mat[i][j] == opp) o++;
                else e++;
            }
            if (s == 2 && e == 1) score += 10;
            if (o == 2 && e == 1) score += 5;
        }

        int s = 0, o = 0, e = 0;
        for (int i = 0; i < 3; i++) {
            if (mat[i][i] == symbol) s++;
            else if (mat[i][i] == opp) o++;
            else e++;
        }
        if (s == 2 && e == 1) score += 10;
        if (o == 2 && e == 1) score += 5;

        s = o = e = 0;
        for (int i = 0; i < 3; i++) {
            if (mat[i][2 - i] == symbol) s++;
            else if (mat[i][2 - i] == opp) o++;
            else e++;
        }
        if (s == 2 && e == 1) score += 10;
        if (o == 2 && e == 1) score += 5;

        return score;
        };

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b[i][j] == '-') {
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    b[i][j] = letter;
                    int sc = evaluate(b, me);
                    if (sc > bestScore) {
                        bestScore = sc;
                        bestX = i;
                        bestY = j;
                        bestC = letter;
                    }
                    b[i][j] = '-';
                }
            }
        }
    }

    cout << player->get_name() << " (Smart AI) chooses: " << bestC
        << " at (" << bestX << "," << bestY << ")\n";

    return new Move<char>(bestX, bestY, bestC);
}




/**
 * @brief Creates a new Player object with a name, symbol, and type.
 *
 * @param name   Name of the player.
 * @param symbol Character used to represent player moves.
 * @param type   HUMAN or COMPUTER.
 * @return Newly created Player pointer.
 */

Player<char>* WordUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Interactively sets up two players (names and types).
 *
 * Prompts both players for:
 *   - Name
 *   - Player type (Human or Computer)
 *
 * Allocates a single WordBoard and assigns it to both players.
 *
 * @return Array of two Player pointers.
 */

Player<char>** WordUI::setup_players() {
    Player<char>** players = new Player<char>*[2];

    string name1;
    cout << "Player 1:\n";
    cout << "Enter name: "; cin >> name1;
    cout << "Choose type: 1.Human 2.Computer: ";
    int choice1; cin >> choice1;
    PlayerType type1 = (choice1 == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN);
    players[0] = create_player(name1, '1', type1);

    string name2;
    cout << "Player 2:\n";
    cout << "Enter name: "; cin >> name2;
    cout << "Choose type: 1.Human 2.Computer: ";
    int choice2; cin >> choice2;
    PlayerType type2 = (choice2 == 2 ? PlayerType::COMPUTER : PlayerType::HUMAN);
    players[1] = create_player(name2, '2', type2);

    WordBoard* board = new WordBoard();
    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    return players;
}

/**
 * @brief Entry point for launching the Word Tic-Tac-Toe game.
 *
 * This function:
 *   - Creates UI and board objects.
 *   - Sets up players.
 *   - Executes the game loop using GameManager.
 *   - Cleans up all allocated memory.
 */

void playWordTTT() {
    WordUI* ui = new WordUI();
    WordBoard* board = new WordBoard();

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