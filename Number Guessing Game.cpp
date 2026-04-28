#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;


int wins = 0;
int losses = 0;
int totalAttempts = 0;
int gamesPlayed = 0;

int highScore = 0;
int lastScore = 0;

void showScoreboard() {
    cout << "\n========== SCOREBOARD ==========\n";
    cout << " Games Played : " << gamesPlayed << "\n";
    cout << " Wins         : " << wins << "\n";
    cout << " Losses       : " << losses << "\n";
    cout << " Current Score  : " << lastScore << "\n";
    cout << " High Score   : " << highScore << "\n";
    cout << "================================\n";
}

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

        int diff = abs(guess - secretNumber);

        if (guess == secretNumber) {
            cout << "\n  *** Correct! You guessed it in " << attempts << " attempts! ***\n";


            lastScore = (maxAttempts - attempts + 1) * 10;


            if (lastScore > highScore) {
                highScore = lastScore;
                cout << "  New High Score!\n";
            }

            cout << "  Your Score: " << lastScore << "\n";

            wins++;
            totalAttempts += attempts;
            gamesPlayed++;
            return;
        }
        else {
            if (diff <= 5) {
                cout << "   Very close! You are very near!\n";
            }
            else if (diff <= 10) {
                cout << "  You are getting closer!\n";
            }

            if (guess < secretNumber) {
                cout << "  Your guess is lower than the actual number.\n";
            } else {
                cout << "  Your guess is higher than the actual number.\n";
            }
        }

        int remaining = maxAttempts - attempts;
        if (remaining > 0)
            cout << "  " << remaining << " attempts remaining.\n\n";
    }

    cout << "\n  GAME OVER! The number was: " << secretNumber << "\n";

    lastScore = 0;

    losses++;
    gamesPlayed++;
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
        cout << "  2. Medium (1-100, 7 attempts)\n";
        cout << "  3. Hard   (1-200, 5 attempts)\n";
        cout << "  Enter choice (1/2/3): ";
        cin >> choice;

        switch (choice) {
            case 1: playGame(50, 10); break;
            case 2: playGame(100, 7); break;
            case 3: playGame(200, 5); break;
            default:
                cout << "  Invalid choice! Starting Medium mode.\n";
                playGame(100, 7);
        }

        showScoreboard();

        cout << "\n  Play again? (y/n): ";
        cin >> playAgain;
    }

    cout << "\n  Final Score:\n";
    showScoreboard();

    cout << "\n  Thanks for playing! Goodbye.\n";
    cout << "==============================\n";
    return 0;
}
