#include <iostream>
#include "Numerical_TTT.h"
#include "MisereTicTacToe.h"

using namespace std;

int main() {
    int choice;

    do {
        cout << "=== Game Menu ===\n";
        cout << "5. Misere Tic-Tac-Toe\n";
        cout << "9. Numerical Tic-Tac-Toe\n";

        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 5:
            run_misere_game();
            break;
        case 9:
            playNumericalTTT();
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
