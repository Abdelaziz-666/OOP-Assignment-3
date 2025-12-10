/**
 * @file main.cpp
 * @brief Main Entry Point for the Gaming Hub
 *
 * @mainpage Gaming Hub - Ultimate Tic-Tac-Toe Collection
 *
 * @section intro_sec Introduction
 * This program is a collection of various Tic-Tac-Toe variants and related games.
 * The main menu allows the player to choose from multiple games, including:
 * - SUS Game
 * - Four In a Row
 * - 5x5 Tic-Tac-Toe
 * - Word Tic-Tac-Toe
 * - Misere Tic-Tac-Toe
 * - Diamond Tic-Tac-Toe
 * - 4x4 Tic-Tac-Toe
 * - Pyramid Tic-Tac-Toe
 * - Numerical Tic-Tac-Toe
 * - Obstacles Tic-Tac-Toe
 * - Infinity Tic-Tac-Toe
 * - Ultimate Tic-Tac-Toe
 * - Memory Tic-Tac-Toe
 *
 * @section usage_sec How to Use
 * 1. Compile the program.
 * 2. Run the executable.
 * 3. Select the desired game by entering its number.
 * 4. Follow the on-screen instructions to play.
 *
 * @section notes_sec Notes
 * - Enter `0` to exit the program.
 * - Invalid selections prompt an error message and re-display the menu.
 * - Each game module has its own rules and gameplay mechanics.
 */

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cstdlib>

#include "Numerical_TTT.h"
#include "TTT_4X4.h"
#include "ObstaclesTTT.h"
#include "WordTTT.h"
#include "SUS_Game.h"
#include "MisereTicTacToe.h"
#include "PyramidTTT.h"
#include "InfinityTTT.h"
#include "FourInARow.h"
#include "TTT_5X5.h"
#include "MemoryTTT.h"

using namespace std;

const string c_reset   = "\033[0m";
const string c_red     = "\033[31m";
const string c_green   = "\033[32m";
const string c_yellow  = "\033[33m";
const string c_blue    = "\033[34m";
const string c_magenta = "\033[35m";
const string c_cyan    = "\033[36m";
const string c_bold    = "\033[1m";

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void printHeader() {
    cout << "\n";
    cout << c_magenta << c_bold;
    cout << "\t  ________    _      __  __  ______ \n";
    cout << "\t /  ______|  / \\    |  \\/  ||  ____|\n";
    cout << "\t | |  __    / _ \\   | \\  / || |__   \n";
    cout << "\t | | |_ |  / ___ \\  | |\\/| ||  __|  \n";
    cout << "\t | |__| | / /   \\ \\ | |  | || |____ \n";
    cout << "\t \\______//_/     \\_\\|_|  |_||______|\n" << c_reset;
    
    cout << "\n";
    cout << c_yellow << "\t         __(.)<  " << c_cyan << "QUACK!" << c_reset << "\n";
    cout << c_yellow << "\t         \\___)   " << c_reset << "\n";
    cout << "\n";
    cout << c_cyan << "\t=========================================\n" << c_reset;
}

struct GameOption {
    string name;
    int id;
};

int main() {
    vector<GameOption> games = {
        {"Standard 3x3 Tic-Tac-Toe", 99},
        {"SUS Game Challenge", 1},
        {"Four In A Row", 2},
        {"5x5 Tic-Tac-Toe", 3},
        {"Word Tic-Tac-Toe", 4},
        {"Misere Tic-Tac-Toe", 5},
        {"4x4 Tic-Tac-Toe", 7},
        {"Pyramid Tic-Tac-Toe", 8},
        {"Numerical Tic-Tac-Toe", 9},
        {"Obstacles Tic-Tac-Toe", 10},
        {"Infinity Tic-Tac-Toe", 11},
        {"Memory Tic-Tac-Toe", 13},
        {"EXIT GAME", 0}
    };

    int choice = -1;

    while (true) {
        clearScreen();
        printHeader();

        cout << c_green << "\tAvailable Games:\n" << c_reset;
        
        for (size_t i = 0; i < games.size(); ++i) {
            if (games[i].id == 0) {
                cout << c_red << "\t [" << games[i].id << "] " << games[i].name << c_reset << "\n";
            } else {
                cout << c_blue << "\t [" << games[i].id << "] " << c_reset << games[i].name << "\n";
            }
        }
        cout << c_cyan << "\t=========================================\n" << c_reset;

        cout << c_bold << "\n >> Enter Game ID to play: " << c_reset;
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << c_red << "\n [!] Invalid Input! Please enter a number.\n" << c_reset;
            cout << "Press Enter to try again...";
            cin.ignore(); cin.get();
            continue;
        }

        if (choice == 0) {
            cout << "\n" << c_magenta << "Thanks for playing! Goodbye! 🦆" << c_reset << "\n";
            break;
        }

        bool found = false;
        for (const auto& game : games) {
            if (game.id == choice) {
                found = true;
                
                clearScreen();
                
                switch (choice) {
                    case 1: playSUSGame(); break;
                    case 2: playFourInARow(); break;
                    case 3: playTTT5x5(); break;
                    case 4: playWordTTT(); break;
                    case 5: run_misere_game(); break;
                    case 7: playTTT4x4(); break;
                    case 8: playPyramidTTT(); break;
                    case 9: playNumericalTTT(); break;
                    case 10: playObstaclesTTT(); break;
                    case 11: playInfinityTTT(); break;
                    case 13: playMemoryTTT(); break;
                    case 99: /* Game 99 */ break;
                }

                cout << "\nPress Enter to return to menu...";
                cin.ignore(); 
                cin.get();
                break;
            }
        }

        if (!found) {
            cout << c_red << "\n [!] Game not found! Check the ID and try again.\n" << c_reset;
            cout << "Press Enter to continue...";
            cin.ignore(); cin.get();
        }
    }

    return 0;
}
