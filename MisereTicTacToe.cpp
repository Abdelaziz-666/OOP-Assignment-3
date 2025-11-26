#include "MisereTicTacToe.h"


// Constructor: Initializes a standard 3x3 Tic-Tac-Toe board.
MisereBoard::MisereBoard() : Board<char>(3, 3) {
    n_moves = 0; // Initialize move counter
}

// updates the board with the player's move
bool MisereBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();

    // 1. Check boundaries (0 to 2 for a 3x3 board)
    if (x < 0 || x >= rows || y < 0 || y >= columns) {
        return false;
    }

    // 2. Check if the cell is already occupied
    if (board[x][y] != 0) {
        return false;
    }

    // Apply the move
    board[x][y] = move->get_symbol();
    n_moves++;
    return true;
}

// Overriding is_win.
bool MisereBoard::is_win(Player<char>* player) {
    return false;
}

// Overriding is_lose.
bool MisereBoard::is_lose(Player<char>* player) {
    char symbol = player->get_symbol();

    // Check rows for 3-in-a-row
    for (int i = 0; i < rows; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
    }

    // Check columns for 3-in-a-row
    for (int j = 0; j < columns; j++) {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }

    return false;
}

// Checks for a draw condition
bool MisereBoard::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_lose(player));
}

// Checks if the game is finished
bool MisereBoard::game_is_over(Player<char>* player) {
    return is_lose(player) || is_draw(player);
}




// Constructor: Sets up the UI with a specific welcome message for Misere rules.
MisereUI::MisereUI(int cellWidth) : UI<char>("Welcome to Misere Tic-Tac-Toe!\n(Inverse Rule: If you get 3-in-a-row, you LOSE)", cellWidth) {
    // Seed the random number generator for the AI players
    srand(static_cast<unsigned int>(time(0)));
}

Player<char>* MisereUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// Handles input for both Human and Computer players
Move<char>* MisereUI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        // Human Input logic
        cout << "\n" << player->get_name() << " (" << player->get_symbol() << "), enter your move (row col): ";
        cin >> x >> y;
        
        // Input validation (basic check to ensure integers were entered)
        while (cin.fail()) {
            cin.clear(); // clear error flags
            cin.ignore(256, '\n'); // discard invalid input
            cout << "Invalid input. Please enter numbers for row and col: ";
            cin >> x >> y;
        }
    } 
    else {
        // Computer (Random) Logic
        // We generate random coordinates. The GameManager loop will handle validation
        // if we pick an occupied spot, update_board returns false, and we get called again).
        
        x = rand() % 3; 
        y = rand() % 3; 
    }

    return new Move<char>(x, y, player->get_symbol());
}



void run_misere_game() {
    // Create the specific board (Game 5: Misere)
    MisereBoard* board = new MisereBoard();

    // Create the specific UI
    MisereUI* ui = new MisereUI();

    // Set up players (The UI will ask for names and types: Human/Computer)
    Player<char>** players = ui->setup_players();

    // Create the Game Manager
    GameManager<char> game(board, players, ui);

    // Start the game
    game.run();

    // Cleanup to prevent memory leaks
    delete board;
    delete ui;
    delete players[0];
    delete players[1];
    delete[] players;
}