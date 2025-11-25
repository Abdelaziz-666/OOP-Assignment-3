#pragma once
#ifndef _WORD_TTT_H
#define _WORD_TTT_H

#include "BoardGame_Classes.h"
#include <set>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <vector>
#include <cstdlib>
#include <ctime>

// =================== WordBoard ===================
// Derived class from abstract Board<char> to implement Word Tic-Tac-Toe
class WordBoard : public Board<char> {
    std::set<std::string> dictionary; // Holds valid 3-letter words
    char blank_symbol = '-';           // Symbol for empty cells

public:
    // Constructor initializes 3x3 board and loads dictionary
    WordBoard() : Board<char>(3, 3) {
        for (auto& row : board)
            for (auto& cell : row)
                cell = blank_symbol;
        load_dictionary("dic.txt"); // load valid words
    }

    void load_dictionary(const std::string& filename); // Load words from file

    // Override abstract methods from Board<char>
    bool update_board(Move<char>* move) override;    // Place a letter on the board
    bool is_win(Player<char>*) override;            // Checks if a valid word is formed
    bool is_lose(Player<char>*) override { return false; } // Not used
    bool is_draw(Player<char>*) override;           // Board full without winning word
    bool game_is_over(Player<char>*) override;      // Combine win/draw checks
};

// =================== WordUI ===================
// Derived class from abstract UI<char> to handle player input and AI
class WordUI : public UI<char> {
public:
    WordUI() : UI<char>("Welcome to Word Tic-Tac-Toe", 3) {
        srand((unsigned)time(nullptr)); // seed random for AI moves
    }

    Move<char>* get_move(Player<char>* player) override;        // Get move from human or AI
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override; // Create Player object
    Player<char>** setup_players() override;                    // Setup two players

};

// =================== Game Launcher ===================
void playWordTTT(); // Function to setup and run the Word Tic-Tac-Toe game

#endif // _WORD_TTT_H
