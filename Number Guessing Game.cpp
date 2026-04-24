#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

void playGame(int maxNumber, int maxAttempts) {
    int secretNumber = (rand() % maxNumber) + 1;
    int guess = 0;
    int attempts = 0;

    cout << "\n  Guess the number between 1 and " << maxNumber << "!\n";
    cout << "  You have " << maxAttempts << " attempts.\n\n";

    while (attempts < maxAttempts) {
        cout << "  Attempt " << (attempts + 1) << "/" << maxAttempts << " -> Enter guess: ";

        if (!(cin >> guess)) {
            cout << "  Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        attempts++;

        if (guess < 1 || guess > maxNumber) {
            cout << "  Out of range! Guess between 1 and " << maxNumber << ".\n\n";
            attempts--;
            continue;
        }

        if (guess == secretNumber) {
            cout << "\n  *** Correct! You guessed it in " << attempts << " attempts! ***\n";
            return;
        } else if (guess < secretNumber) {
            cout << "  Lower than actual Number! \n";
        } else {
            cout << "  Higher than actual number! \n ";
        }

        int remaining = maxAttempts - attempts;
        if (remaining > 0)
            cout <<"  "<< remaining << " attempts remaining.\n\n";
    }

    cout << "\n  GAME OVER! The number was: " << secretNumber << "\n";
}

int main() {
    srand(time(0));

    cout << "==============================\n";
    cout << "     NUMBER GUESSING GAME     \n";
    cout << "==============================\n";

    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        int choice;
        cout << "\n  Select Difficulty:\n";
        cout << "  1. Easy   (1-50,  10 attempts)\n";
        cout << "  2. Medium (1-100,  7 attempts)\n";
        cout << "  3. Hard   (1-200,  5 attempts)\n";
        cout << "  Enter choice (1/2/3): ";
        cin >> choice;

        switch (choice) {
            case 1: playGame(50,  10); break;
            case 2: playGame(100,  7); break;
            case 3: playGame(200,  5); break;
            default:
                cout << "  Invalid choice! Starting Medium mode.\n";
                playGame(100, 7);
        }

        cout << "\n  Play again? (y/n): ";
        cin >> playAgain;
    }

    cout << "\n  Thanks for playing! Goodbye.\n";
    cout << "==============================\n";
    return 0;
}
