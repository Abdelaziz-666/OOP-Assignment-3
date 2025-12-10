/**
 * @file Word_TTT.h
 * @brief Declarations for Word Tic-Tac-Toe game (3x3 grid forming words).
 *
 * This file contains:
 * - WordBoard: Board logic for Word Tic-Tac-Toe
 * - WordUI: User interface and AI handling
 * - playWordTTT(): Main game launcher
 */

 /**
  * @class WordBoard
  * @brief Implements a 3x3 Word Tic-Tac-Toe board.
  *
  * Stores letters on the board and checks if a valid 3-letter word
  * is formed using a dictionary loaded from a file.
  */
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


class WordBoard : public Board<char> {
    std::set<std::string> dictionary; ///< Holds valid 3-letter words
    char blank_symbol = '-';           ///< Symbol for empty cells

public:
    /**
     * @brief Constructs a 3x3 WordBoard and loads dictionary.
     *
     * Initializes all cells with blank_symbol ('-').
     * Loads valid words from "dic.txt".
     */
    WordBoard() : Board<char>(3, 3) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = blank_symbol;
            }
        }
        load_dictionary("dic.txt"); ///< Load valid words
    }

    /**
     * @brief Loads valid 3-letter words from a file.
     * @param filename Name of dictionary file
     */
    void load_dictionary(const std::string& filename);

    /**
     * @brief Places a letter on the board.
     * @param move Pointer to Move object containing row, column, and symbol
     * @return true if move is valid and placed
     * @return false if cell is occupied or invalid
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has formed a valid 3-letter word.
     * @param player Pointer to the player
     * @return true if a valid word is formed
     * @return false otherwise
     */
    bool is_win(Player<char>*) override;

    /**
     * @brief Losing condition is not used in Word Tic-Tac-Toe.
     * @param player Pointer to player
     * @return false always
     */
    bool is_lose(Player<char>*) override { return false; }

    /**
     * @brief Checks if the board is full and no winning word is formed.
     * @param player Pointer to player
     * @return true if draw condition is met
     * @return false otherwise
     */
    bool is_draw(Player<char>*) override;

    /**
     * @brief Determines if the game has ended (win or draw).
     * @param player Pointer to player
     * @return true if game is over
     * @return false otherwise
     */
    bool game_is_over(Player<char>*) override;

    // Helper for AI simulation
    void set_cell(int x, int y, char c) {
        if (x >= 0 && x < 3 && y >= 0 && y < 3) {
            board[x][y] = c;
        }
    }

    char get_cell_content(int x, int y) {
        return board[x][y];
    }
};

/**
 * @class WordUI
 * @brief Handles player input and AI for Word Tic-Tac-Toe.
 */
class WordUI : public UI<char> {
public:
    /**
     * @brief Constructs WordUI and seeds random for AI.
     */
    WordUI() : UI<char>("Welcome to Word Tic-Tac-Toe", 3) {
        srand((unsigned)time(nullptr)); ///< Seed random for AI moves
    }

    /**
     * @brief Gets a move from human player or AI.
     * @param player Pointer to current player
     * @return Pointer to Move object
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a Player object.
     * @param name Player's name
     * @param symbol Player symbol (letter)
     * @param type Player type (HUMAN or COMPUTER)
     * @return Pointer to new Player object
     */
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override;

    /**
     * @brief Sets up two players for the game.
     * @return Array of two Player pointers
     */
    Player<char>** setup_players() override;
};

/**
 * @brief Launches the Word Tic-Tac-Toe game.
 */
void playWordTTT();

#endif // _WORD_TTT_H