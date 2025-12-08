#include "Diamond_TicTacToe.h"
#include <climits> // For INT_MAX/MIN
#include <iomanip> // For formatting if needed

// =============================================================================
// Diamond_Board Implementation
// =============================================================================

Diamond_Board::Diamond_Board() : Board<char>(5, 5) {
    // Explicitly initialize board to 0 (empty)
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = 0;
        }
    }
}

bool Diamond_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();

    // Check boundaries
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    // Check if cell is occupied
    if (board[x][y] != 0) return false;

    // Apply move
    board[x][y] = move->get_symbol();
    n_moves++;
    return true;
}

// Helper to count max consecutive symbols in a specific vector (line)
int Diamond_Board::count_consecutive(const vector<char>& line, char symbol) {
    int max_streak = 0;
    int current_streak = 0;
    for (char c : line) {
        if (c == symbol) {
            current_streak++;
            max_streak = max(max_streak, current_streak);
        } else {
            current_streak = 0;
        }
    }
    return max_streak;
}

void Diamond_Board::get_line_stats(char symbol, bool has_3[], bool has_4[]) {
    // Reset flags
    for(int i=0; i<4; i++) { has_3[i] = false; has_4[i] = false; }
    // Direction Indices: 0=Row, 1=Col, 2=MainDiag(\), 3=AntiDiag(/)

    // 1. Check Rows
    for (int i = 0; i < rows; i++) {
        int streak = count_consecutive(board[i], symbol);
        if (streak >= 3) has_3[0] = true;
        if (streak >= 4) has_4[0] = true;
    }

    // 2. Check Columns
    for (int j = 0; j < columns; j++) {
        vector<char> col_vec;
        for (int i = 0; i < rows; i++) col_vec.push_back(board[i][j]);
        int streak = count_consecutive(col_vec, symbol);
        if (streak >= 3) has_3[1] = true;
        if (streak >= 4) has_4[1] = true;
    }

    // 3. Check Main Diagonals (\)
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

    // 4. Check Anti-Diagonals (/)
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

// Win Condition: 3 marks in one direction AND 4 marks in a DIFFERENT direction
bool Diamond_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();
    bool has_3[4] = {0};
    bool has_4[4] = {0};

    get_line_stats(symbol, has_3, has_4);

    for (int dir_4 = 0; dir_4 < 4; dir_4++) {
        for (int dir_3 = 0; dir_3 < 4; dir_3++) {
            if (dir_4 == dir_3) continue; // Must be different directions
            if (has_4[dir_4] && has_3[dir_3]) return true;
        }
    }
    return false;
}

bool Diamond_Board::is_lose(Player<char>* player) {
    return false; // Not applicable for this game
}

bool Diamond_Board::is_draw(Player<char>* player) {
    return (n_moves == 25 && !is_win(player));
}

bool Diamond_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}


// =============================================================================
// Diamond_Player (AI) Implementation
// =============================================================================

Diamond_Player::Diamond_Player(string name, char symbol, PlayerType type) 
    : Player<char>(name, symbol, type) {}

int Diamond_Player::evaluate_board(Diamond_Board* board, char ai_symbol, char human_symbol) {
    Player<char> tempAI("AI", ai_symbol, PlayerType::COMPUTER);
    Player<char> tempHuman("Human", human_symbol, PlayerType::HUMAN);

    if (board->is_win(&tempAI)) return 1000;
    if (board->is_win(&tempHuman)) return -1000;

    bool ai_3[4], ai_4[4], hu_3[4], hu_4[4];
    board->get_line_stats(ai_symbol, ai_3, ai_4);
    board->get_line_stats(human_symbol, hu_3, hu_4);

    int score = 0;
    for(int i=0; i<4; i++) {
        if(ai_4[i]) score += 50;
        if(ai_3[i]) score += 10;
        if(hu_4[i]) score -= 60; 
        if(hu_3[i]) score -= 15;
    }
    
    // Slight bonus for center control
    auto matrix = board->get_board_matrix();
    if(matrix[2][2] == ai_symbol) score += 5;

    return score;
}

int Diamond_Player::minimax(Diamond_Board* board, int depth, bool is_max, int alpha, int beta, char ai_symbol, char human_symbol) {
    Player<char> tempAI("AI", ai_symbol, PlayerType::COMPUTER);
    Player<char> tempHuman("Human", human_symbol, PlayerType::HUMAN);

    if (board->is_win(&tempAI)) return 1000 + depth; 
    if (board->is_win(&tempHuman)) return -1000 - depth; 
    if (board->is_draw(&tempAI) || depth == 0) {
        return evaluate_board(board, ai_symbol, human_symbol);
    }

    vector<pair<int, int>> moves;
    auto matrix = board->get_board_matrix();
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
    } else {
        int best = INT_MAX;
        for (auto m : moves) {
            board->set_cell(m.first, m.second, human_symbol);
            board->increment_moves();

            best = min(best, minimax(board, depth - 1, true, alpha, beta, ai_symbol, human_symbol));
            
            board->set_cell(m.first, m.second, 0);
            board->decrement_moves();

            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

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


// =============================================================================
// Diamond_UI Implementation
// =============================================================================

Player<char>* Diamond_UI::create_player(string& name, char symbol, PlayerType type) {
    if (type == PlayerType::COMPUTER) {
        return new Diamond_Player(name, symbol, type);
    }
    return new Player<char>(name, symbol, type);
}

Move<char>* Diamond_UI::get_move(Player<char>* player) {
    // 1. Handle Smart AI
    if (player->get_type() == PlayerType::COMPUTER) {
        Diamond_Player* ai_player = dynamic_cast<Diamond_Player*>(player);
        if (ai_player) {
            cout << "AI (" << player->get_name() << ") is calculating..." << endl;
            return ai_player->get_optimal_move(player->get_board_ptr());
        }
        
        // Fallback Logic: Pick first empty cell if AI cast fails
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
    
    // 2. Handle Human Input
    int x, y;
    while (true) {
        cout << player->get_name() << " (" << player->get_symbol() << "), enter row and col (0-4): ";
        if (cin >> x >> y) {
            if (x >= 0 && x < 5 && y >= 0 && y < 5) {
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