#include <iostream>
#include "Numerical_TTT.h"
#include "TTT_4X4.h"
using namespace std;

int main() {
    int choice;

    do {
        cout << "=== Games Menu ===\n";
        cout << "7. 4X4 Tic-Tac-Toe\n";
        cout << "9. Numerical Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 7: 
            playTTT4x4();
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
