#include "FourInARow.h"
#include <iostream>
#include <algorithm> // لاستخدام max و min
#include <cmath>     // للعمليات الرياضية

using namespace std;

// دالة مسح الشاشة (تعمل على جميع الأنظمة)
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

// ==========================================
// Implementation of FourInARow_Board
// ==========================================

FourInARow_Board::FourInARow_Board() : Board<char>(6, 7) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = ' ';
        }
    }
}

FourInARow_Board::~FourInARow_Board() {}

int FourInARow_Board::get_available_row(int col) const {
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == ' ') return i;
    }
    return -1;
}

bool FourInARow_Board::update_board(Move<char>* move) {
    int col = move->get_y();
    if (col < 0 || col >= columns) return false;
    int row = get_available_row(col);
    if (row != -1) {
        board[row][col] = move->get_symbol();
        n_moves++;
        return true;
    }
    return false;
}

bool FourInARow_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    winning_cells.clear();

    // Check Horizontal
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns - 3; c++) {
            if (board[r][c] == s && board[r][c+1] == s && board[r][c+2] == s && board[r][c+3] == s) {
                for(int k=0; k<4; k++) winning_cells.push_back({r, c+k});
                return true;
            }
        }
    }
    // Check Vertical
    for (int r = 0; r < rows - 3; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == s && board[r+1][c] == s && board[r+2][c] == s && board[r+3][c] == s) {
                for(int k=0; k<4; k++) winning_cells.push_back({r+k, c});
                return true;
            }
        }
    }
    // Check Diagonal (Slope Down)
    for (int r = 0; r < rows - 3; r++) {
        for (int c = 0; c < columns - 3; c++) {
            if (board[r][c] == s && board[r+1][c+1] == s && board[r+2][c+2] == s && board[r+3][c+3] == s) {
                for(int k=0; k<4; k++) winning_cells.push_back({r+k, c+k});
                return true;
            }
        }
    }
    // Check Diagonal (Slope Up)
    for (int r = 3; r < rows; r++) {
        for (int c = 0; c < columns - 3; c++) {
            if (board[r][c] == s && board[r-1][c+1] == s && board[r-2][c+2] == s && board[r-3][c+3] == s) {
                for(int k=0; k<4; k++) winning_cells.push_back({r-k, c+k});
                return true;
            }
        }
    }
    return false;
}

bool FourInARow_Board::is_lose(Player<char>* player) { return false; }
bool FourInARow_Board::is_draw(Player<char>* player) { return (n_moves == rows * columns) && !is_win(player); }
bool FourInARow_Board::game_is_over(Player<char>* player) { return is_win(player) || is_draw(player); }

// ==========================================
// Implementation of FourInARow_UI
// ==========================================

FourInARow_UI::FourInARow_UI() : UI<char>("", 0) {}

Player<char>* FourInARow_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

void FourInARow_UI::display_colored_board(FourInARow_Board& b) {
    vector<vector<char>> matrix = b.get_board_matrix();

    // Header
    cout << "\n    ";
    for (int j = 0; j < 7; ++j) cout << YELLOW << "  " << j << " " << RESET;
    cout << "\n   " << BLUE << "╔═══════════════════════════╗" << RESET << "\n";

    for (int i = 0; i < 6; ++i) {
        cout << YELLOW << " " << i << " " << RESET << BLUE << "║" << RESET;
        for (int j = 0; j < 7; ++j) {
            char cell = matrix[i][j];

            bool isWinningCell = false;
            for (auto p : b.winning_cells) {
                if (p.first == i && p.second == j) {
                    isWinningCell = true;
                    break;
                }
            }

            cout << " ";

            if (isWinningCell) {
                // تلوين الحرف فقط للحفاظ على التنسيق
                cout << GREEN_BG << BOLD << cell << RESET;
            } else if (cell == 'X') {
                cout << RED << BOLD << cell << RESET;
            } else if (cell == 'O') {
                cout << BLUE << BOLD << cell << RESET;
            } else {
                cout << ".";
            }
            cout << " ";

            if (j < 6) cout << "|";
        }
        cout << BLUE << "║" << RESET << "\n";
        if (i < 5) cout << "   " << BLUE << "║" << RESET << "---+---+---+---+---+---+---" << BLUE << "║" << RESET << "\n";
    }
    cout << "   " << BLUE << "╚═══════════════════════════╝" << RESET << "\n";
    cout << endl;
}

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
    } else {
        // AI Logic
        cout << YELLOW << player->get_name() << " is thinking..." << RESET << "\n";

        char cpuSymbol = player->get_symbol();
        char humanSymbol = (cpuSymbol == 'X') ? 'O' : 'X';

        // استخدام قيمة صغيرة جداً بدلاً من INT_MIN
        int bestScore = -100000000;
        int bestCol = -1;
        vector<int> validCols;
        for(int c=0; c<7; ++c) if(board->get_available_row(c) != -1) validCols.push_back(c);

        // حركة ذكية للبداية: اللعب في المنتصف
        if (board->get_board_matrix()[5][3] == ' ') {
            bool isEmpty = true;
            for(auto row : board->get_board_matrix()) for(auto cell : row) if(cell != ' ') isEmpty = false;
            if(isEmpty) return new Move<char>(0, 3, cpuSymbol);
        }

        for (int c : validCols) {
            FourInARow_Board tempBoard = *board;
            Move<char> tempMove(0, c, cpuSymbol);
            tempBoard.update_board(&tempMove);
            // Alpha-Beta ranges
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

int FourInARow_UI::evaluate_board(FourInARow_Board& b, char symbol) {
    int score = 0;
    vector<vector<char>> matrix = b.get_board_matrix();
    for(int r=0; r<6; ++r) if(matrix[r][3] == symbol) score += 4;
    score += count_sequences(matrix, symbol, 4) * 10000;
    score += count_sequences(matrix, symbol, 3) * 100;
    score += count_sequences(matrix, symbol, 2) * 10;
    return score;
}

int FourInARow_UI::count_sequences(const vector<vector<char>>& b, char symbol, int length) {
    int count = 0;
    // Horizontal
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7 - length + 1; c++) {
            int my = 0, empty = 0;
            for(int k=0; k<length; k++) {
                if(b[r][c+k] == symbol) my++; else if(b[r][c+k] == ' ') empty++;
            }
            if(my == length && empty == 0) count++;
            else if(length < 4 && my == length && empty == (4-length)) count++;
        }
    }
    // Vertical
    for (int c = 0; c < 7; c++) {
        for (int r = 0; r < 6 - length + 1; r++) {
            int my = 0, empty = 0;
            for(int k=0; k<length; k++) {
                if(b[r+k][c] == symbol) my++; else if(b[r+k][c] == ' ') empty++;
            }
            if(my == length && empty == 0) count++;
            else if(length < 4 && my == length && empty == (4-length)) count++;
        }
    }
    // Diagonals
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            int myPiece = 0, empty = 0;
            for(int k=0; k<length; k++) {
                if(b[r+k][c+k] == symbol) myPiece++; else if(b[r+k][c+k] == ' ') empty++;
            }
            if(myPiece == length && empty == 0) count++;
            else if(length < 4 && myPiece == length && empty == (length-myPiece)) count++;
        }
    }
    for (int r = 0; r < 3; r++) {
        for (int c = 3; c < 7; c++) {
            int myPiece = 0, empty = 0;
            for(int k=0; k<length; k++) {
                if(b[r+k][c-k] == symbol) myPiece++; else if(b[r+k][c-k] == ' ') empty++;
            }
            if(myPiece == length && empty == 0) count++;
            else if(length < 4 && myPiece == length && empty == (length-myPiece)) count++;
        }
    }
    return count;
}

int FourInARow_UI::minimax(FourInARow_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol, int alpha, int beta) {
    Player<char> cpu("CPU", cpuSymbol, PlayerType::COMPUTER);
    Player<char> human("Human", humanSymbol, PlayerType::HUMAN);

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

                // استخدام دالة max من مكتبة algorithm
                maxEval = max(maxEval, eval);
                alpha = max(alpha, eval);
                if (beta <= alpha) break;
            }
        }
        return maxEval;
    } else {
        int minEval = 100000000;
        for (int c = 0; c < 7; c++) {
            if (board.get_available_row(c) != -1) {
                FourInARow_Board tempBoard = board;
                Move<char> move(0, c, humanSymbol);
                tempBoard.update_board(&move);
                int eval = minimax(tempBoard, depth - 1, true, cpuSymbol, humanSymbol, alpha, beta);

                // استخدام دالة min من مكتبة algorithm
                minEval = min(minEval, eval);
                beta = min(beta, eval);
                if (beta <= alpha) break;
            }
        }
        return minEval;
    }
}

// ------------------------------------------------------------------
// Main Game Function
// ------------------------------------------------------------------
void playFourInARow() {
    clear_screen();
    int choice;
    cout << YELLOW << "=== " << BOLD << "Four-in-a-Row (Connect 4)" << RESET << YELLOW << " ===\n" << RESET;
    cout << "1. Human vs Human\n";
    cout << "2. Human vs Smart AI\n";
    cout << "3. Smart AI vs Smart AI\n"; // الخيار الجديد
    cout << "Enter choice: ";
    cin >> choice;

    Player<char>* players[2];
    FourInARow_Board* board = new FourInARow_Board();
    FourInARow_UI* ui = new FourInARow_UI();

    if (choice == 3) {
        // AI vs AI Setup
        players[0] = new Player<char>("Smart AI 1", 'X', PlayerType::COMPUTER);
        players[1] = new Player<char>("Smart AI 2", 'O', PlayerType::COMPUTER);
    }
    else {
        // Setup Player 1 (Human)
        string name1;
        cout << "Enter Player 1 name: "; cin >> name1;
        players[0] = new Player<char>(name1, 'X', PlayerType::HUMAN);

        // Setup Player 2 (Human or AI)
        if (choice == 2) {
            players[1] = new Player<char>("Smart Computer", 'O', PlayerType::COMPUTER);
        } else {
            string name2;
            cout << "Enter Player 2 name: "; cin >> name2;
            players[1] = new Player<char>(name2, 'O', PlayerType::HUMAN);
        }
    }

    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    // Custom Game Loop
    Player<char>* currPlayer = players[0];
    while (true) {
        clear_screen();
        cout << YELLOW << "=== Four-in-a-Row ===" << RESET << endl;
        ui->display_colored_board(*board);

        Move<char>* move = ui->get_move(currPlayer);
        while (!board->update_board(move)) {
            move = ui->get_move(currPlayer);
        }

        if (board->is_win(currPlayer)) {
            clear_screen();
            cout << GREEN_BG << BOLD << "    GAME OVER!    " << RESET << endl;
            ui->display_colored_board(*board);
            cout << YELLOW << BOLD << currPlayer->get_name() << " Wins!" << RESET << endl;
            break;
        }
        if (board->is_draw(currPlayer)) {
            clear_screen();
            ui->display_colored_board(*board);
            cout << YELLOW << "It's a Draw!" << RESET << endl;
            break;
        }

        currPlayer = (currPlayer == players[0]) ? players[1] : players[0];
    }

    delete board;
    delete ui;
    delete players[0];
    delete players[1];

    cout << "\nPress Enter to return to menu...";
    cin.ignore(); cin.get();
}