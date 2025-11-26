#include "TTT_4X4.h"

// =================== TTT4_Board ===================
// Constructor: initialize 4x4 board and set starting positions
TTT4_Board::TTT4_Board() : Board<char>(4, 4) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;  // fill all cells with blank
    init_start_positions();    // set example starting positions
}

// Set example starting positions for the game
void TTT4_Board::init_start_positions() {
    // Top-left row
    board[0][0] = 'O'; board[0][1] = 'X';
    board[0][2] = 'O'; board[0][3] = 'X';
    // Bottom-left row
    board[3][0] = 'X'; board[3][1] = 'O';
    board[3][2] = 'X'; board[3][3] = 'O';
}

// Move a token from one cell to an adjacent empty cell
bool TTT4_Board::move_token(int from_x, int from_y, int to_x, int to_y, char symbol) {
    // Check bounds
    if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4 ||
        to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4) return false;
    // Check ownership and destination is blank
    if (board[from_x][from_y] != symbol || board[to_x][to_y] != blank_symbol) return false;
    // Only adjacent moves allowed (horizontal or vertical)
    if (!((abs(from_x - to_x) == 1 && from_y == to_y) || (abs(from_y - to_y) == 1 && from_x == to_x)))
        return false;

    // Perform move
    board[to_x][to_y] = symbol;
    board[from_x][from_y] = blank_symbol;
    return true;
}

// Update board using Move object (destination only)
bool TTT4_Board::update_board(Move<char>* move) {
    // Global from_x/from_y used for compatibility with library
    extern int g_from_x, g_from_y;
    return move_token(g_from_x, g_from_y, move->get_x(), move->get_y(), move->get_symbol());
}

// Abstract methods implementations
bool TTT4_Board::is_lose(Player<char>* player) { return false; }  // not used
bool TTT4_Board::is_draw(Player<char>* player) {
    // Draw if no blank cells remain
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (board[i][j] == blank_symbol) return false;
    return true;
}

// Check win conditions (rows, columns, diagonals)
bool TTT4_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    // Rows and columns
    for (int i = 0; i < 4; i++)
        for (int j = 0; j <= 1; j++)
            if ((board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) ||
                (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s))
                return true;

    // Diagonals (both main and anti)
    if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][1] == s && board[1][2] == s && board[2][3] == s) ||
        (board[1][0] == s && board[2][1] == s && board[3][2] == s) ||
        (board[1][1] == s && board[2][2] == s && board[3][3] == s) ||

        (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][3] == s && board[1][2] == s && board[2][1] == s) ||
        (board[1][2] == s && board[2][1] == s && board[3][0] == s) ||
        (board[1][3] == s && board[2][2] == s && board[3][1] == s))
        return true;

    return false;
}

// Check if game over (win or draw)
bool TTT4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// =================== TTT4_UI ===================
// Constructor with game name and some UI ID
TTT4_UI::TTT4_UI() : UI<char>("Welcome to 4x4 Moving Tic-Tac-Toe", 3) {}

int minimax(
    TTT4_Board& board,
    char mySymbol,
    char oppSymbol,
    int depth,
    int& fromX,
    int& fromY,
    int& toX,
    int& toY,
    bool isMaxPlayer
) {
    // Simple evaluation
    Player<char> me("AI", mySymbol, PlayerType::AI);
    Player<char> opp("OPP", oppSymbol, PlayerType::AI);

    if (board.is_win(&me)) return 10;
    if (board.is_win(&opp)) return -10;
    if (depth == 0) return 0;

    int bestScore = isMaxPlayer ? -1000 : 1000;

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {

            bool isMyPiece =
                isMaxPlayer
                ? (board.get_board_matrix()[row][col] == mySymbol)
                : (board.get_board_matrix()[row][col] == oppSymbol);

            if (isMyPiece) {

                int dirX[] = { 1, -1, 0, 0 };
                int dirY[] = { 0, 0, 1, -1 };

                for (int dir = 0; dir < 4; dir++) {

                    int nextX = row + dirX[dir];
                    int nextY = col + dirY[dir];

                    bool insideBoard =
                        nextX >= 0 && nextX < 4 &&
                        nextY >= 0 && nextY < 4;

                    if (insideBoard &&
                        board.get_board_matrix()[nextX][nextY] == TTT4_Board::blank_symbol) {

                        TTT4_Board tempBoard = board;

                        tempBoard.move_token(
                            row,
                            col,
                            nextX,
                            nextY,
                            isMaxPlayer ? mySymbol : oppSymbol
                        );

                        int tmpFromX, tmpFromY, tmpToX, tmpToY;

                        int score = minimax(
                            tempBoard,
                            mySymbol,
                            oppSymbol,
                            depth - 1,
                            tmpFromX,
                            tmpFromY,
                            tmpToX,
                            tmpToY,
                            !isMaxPlayer
                        );

                        if (isMaxPlayer && score > bestScore) {
                            bestScore = score;
                            fromX = row;
                            fromY = col;
                            toX = nextX;
                            toY = nextY;
                        }
                        else if (!isMaxPlayer && score < bestScore) {
                            bestScore = score;
                        }
                    }
                }
            }
        }
    }

    return bestScore;
}



// Global variables to store source cell for moves
int g_from_x = -1, g_from_y = -1;

// Get move from human or computer
Move<char>* TTT4_UI::get_move(Player<char>* player) {
    int to_x = -1, to_y = -1;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s turn. Enter from_x from_y to_x to_y (0-3): ";
        cin >> g_from_x >> g_from_y >> to_x >> to_y;
    }
    else if (player->get_type() == PlayerType::AI) {
        char my_symbol = player->get_symbol();
        char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';
        int best_from_x = -1, best_from_y = -1, best_to_x = -1, best_to_y = -1;
        TTT4_Board board_copy = *dynamic_cast<TTT4_Board*>(player->get_board_ptr());
        minimax(board_copy, my_symbol, opp_symbol, 3, best_from_x, best_from_y, best_to_x, best_to_y, true);

        g_from_x = best_from_x;
        g_from_y = best_from_y;
        to_x = best_to_x;
        to_y = best_to_y;

        cout << player->get_name() << " (SMART AI) moves from "
            << g_from_x << "," << g_from_y << " to "
            << to_x << "," << to_y << endl;
    }
    else if (player->get_type() == PlayerType::RANDOM) {
        // COMPUTER: pick first movable token and adjacent empty cell
        auto b = player->get_board_ptr()->get_board_matrix();
        bool found = false;
        for (int i = 0; i < 4 && !found; i++) {
            for (int j = 0; j < 4 && !found; j++) {
                if (b[i][j] == player->get_symbol()) {
                    int dx[] = { 1,-1,0,0 }, dy[] = { 0,0,1,-1 };
                    for (int k = 0; k < 4; k++) {
                        int nx = i + dx[k], ny = j + dy[k];
                        if (nx >= 0 && nx < 4 && ny >= 0 && ny < 4 && b[nx][ny] == TTT4_Board::blank_symbol) {
                            g_from_x = i; g_from_y = j; to_x = nx; to_y = ny;
                            cout << player->get_name() << " moves from "
                                << g_from_x << "," << g_from_y << " to "
                                << to_x << "," << to_y << endl;
                            found = true; break;
                        }
                    }
                }
            }
        }
    }

    return new Move<char>(to_x, to_y, player->get_symbol()); // destination only
}

// Create player object
Player<char>* TTT4_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// =================== playTTT4x4 ===================
// Setup and run the 4x4 moving Tic-Tac-Toe game
void playTTT4x4() {
    TTT4_UI* ui = new TTT4_UI();
    TTT4_Board* board = new TTT4_Board();

    Player<char>* players[2];

    string name;
    int type_choice;
    cout << "Enter name for Player 1: ";
    cin >> name;
    cout << "Is Player 2 \n1. Human \n2. Smart Ai \n3. Random Computer\n ";
    cin >> type_choice;
    PlayerType p1_type;
    if (type_choice == 2) {
        p1_type = PlayerType::AI;
    }
    else if (type_choice == 3) {
        p1_type = PlayerType::RANDOM;
    }
    else {
        p1_type = PlayerType::HUMAN;
    }
    players[0] = ui->create_player(name, 'X', p1_type);

    // setup Player 2
    cout << "Enter name for Player 2: ";
    cin >> name;
    cout << "Is Player 2 \n1. Human \n2. Smart Ai \n3.Random Computer\n ";
    cin >> type_choice;
    PlayerType p2_type;
    if (type_choice == 2) {
        p2_type = PlayerType::AI;
    }
    else if (type_choice == 3) {
        p2_type = PlayerType::RANDOM;
    }
    else {
        p2_type = PlayerType::HUMAN;
    }

    players[1] = ui->create_player(name, 'O', p2_type);


    GameManager<char> game(board, players, ui);   // create game manager
    game.run();                                   // run the game loop

    // Cleanup memory
    delete players[0];
    delete players[1];
    delete board;
    delete ui;
}
