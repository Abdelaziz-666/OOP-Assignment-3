#include <iostream>
#include "Numerical_TTT.h"
#include "TTT_4X4.h"
#include "ObstaclesTTT.h"
#include "WordTTT.h"
#include "SUS_Game.h"
#include "MisereTicTacToe.h"
#include "Diamond_TicTacToe.h"
#include "Ultimate_TTT.h"

#include "PyramidTTT.h"
#include "InfinityTTT.h"
#include "FourInARow.h"
#include "TTT_5X5.h"
#include "MemoryTTT.h"
using namespace std;

int main() {
    int choice;

    do {
        cout << "=== Games Menu ===\n";
        cout << "1. SUS Game\n";
        cout << "2. Four In a Row Game\n";
        cout << "3. 5X5 Tic-Tac-Toe\n";
        cout << "4. Word Tic-Tac-Toe\n";
        cout << "5. Misere Tic-Tac-Toe\n";
        cout << "6. Diamond Tic-Tac-Toe\n";
        cout <<"7. 4X4 Tic-Tac-Toe\n";
        cout << "8. Pyramid Tic-Tac-Toe\n";
        cout << "9. Numerical Tic-Tac-Toe\n";
        cout << "10. Obstacles Tic-Tac-Toe \n";
        cout << "11. Infinity Tic-Tac-Toe\n";
        cout << "12. Ultimate Tic-Tac-Toe\n";
        cout << "13. Memory Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1 :
            playSUSGame();
            break;
        case 2:
            playFourInARow();
            break;
        case 3:
            playTTT5x5();
            break;
        case 4:
            playWordTTT();
            break;
        case 5:
            run_misere_game();
            break;
        case 6:
            playDiamondTTT();
            break;
        case 7: 
            playTTT4x4();
            break;
        case 8:
            playPyramidTTT();
            break;
        case 9:
            playNumericalTTT();
            break;
        case 10:
            playObstaclesTTT();
            break;
        case 12:
            playUltimateTTT();
            break;
        case 11:
            playInfinityTTT();
            break;
        case 13:
            playMemoryTTT();
            break;
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
