#include "WordTTT.h"
#include <iostream>
#include <ctime>

using namespace std;

// ====== Dictionary loader ======
// Load 3-letter words from file into a set for quick lookup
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

// ====== Update board ======
// Place a letter on the board if cell is empty
bool WordBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char c = move->get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3) return false; // bounds check
    if (board[x][y] != '-') return false;                  // already occupied

    board[x][y] = c;                                      // place letter
    return true;
}

// ====== Win check ======
// Check all rows, columns, and diagonals for 3-letter words in dictionary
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

// ====== Draw check ======
// Draw if all cells are filled and no winner
bool WordBoard::is_draw(Player<char>*) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '-') return false;
    return true;
}

// Check if game is over (win or draw)
bool WordBoard::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// ====== UI: get_move ======
// Ask human for input or generate random move for computer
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




// ====== UI: create player ======
// Create a Player object with given name, symbol, and type
Player<char>* WordUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// ====== UI: setup players ======
// Ask users for names and types, set board for both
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

// ====== playWordTTT ======
// Setup game and run loop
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