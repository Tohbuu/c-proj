#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int secretNumber;
    int guess;
    int attempts = 0;

    srand((unsigned int) time(NULL));
    secretNumber = rand() % 100 + 1;

    printf("Number Guessing Game\n");
    printf("I am thinking of a number between 1 and 100.\n");

    while (1) {
        printf("Enter your guess: ");
        if (scanf("%d", &guess) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }

        attempts++;

        if (guess < secretNumber) {
            printf("Too low. Try again.\n");
        } else if (guess > secretNumber) {
            printf("Too high. Try again.\n");
        } else {
            printf("Correct! You guessed it in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}
