#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

int puzzle[SIZE][SIZE] = 
{
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

int solution[SIZE][SIZE] = 
{
    {5, 3, 4, 6, 7, 8, 9, 1, 2},
    {6, 7, 2, 1, 9, 5, 3, 4, 8},
    {1, 9, 8, 3, 4, 2, 5, 6, 7},
    {8, 5, 9, 7, 6, 1, 4, 2, 3},
    {4, 2, 6, 8, 5, 3, 7, 9, 1},
    {7, 1, 3, 9, 2, 4, 8, 5, 6},
    {9, 6, 1, 5, 3, 7, 2, 8, 4},
    {2, 8, 7, 4, 1, 9, 6, 3, 5},
    {3, 4, 5, 2, 8, 6, 1, 7, 9}
};

void printBoard();
int isComplete();
void playGame();

int main()
{
    int choice;
    while (1)
    {
        printf("\n=== SUDOKU GAME ===\n");
        printf("1. Play Game\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            playGame();
            break;
        case 2:
            printf("Thank you for playing!\n");
            exit(0);
        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

void playGame()
{
    int row, col, num;
    int mistakes = 0;

    while (!isComplete())
    {
        printBoard();

        printf("\nEnter row (0-8), column (0-8), and number (1-9): ");
        scanf("%d %d %d", &row, &col, &num);

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || num < 1 || num > 9)
        {
            printf("Invalid input! Try again.\n");
            continue;
        }

        if (puzzle[row][col] != 0)
        {
            printf("Cannot change original puzzle value.\n");
            continue;
        }

        if (solution[row][col] == num)
        {
            puzzle[row][col] = num;
            printf("Correct move!\n");
        }
        else
        {
            mistakes++;
            printf("Wrong move! Mistakes: %d/5\n", mistakes);

            if (mistakes == 5)
            {
                printf("You made 5 mistakes. Game Over!\n");
                return;
            }
        }
    }

    printBoard();
    printf("\nCongratulations! You completed the Sudoku ??\n");
}

void printBoard()
{
    printf("\nSudoku Board:\n");

    for (int i = 0; i < SIZE; i++)
    {
        if (i % 3 == 0 && i != 0)
            printf("---------------------\n");

        for (int j = 0; j < SIZE; j++)
        {
            if (j % 3 == 0 && j != 0)
                printf("| ");

            if (puzzle[i][j] == 0)
                printf("_ ");
            else
                printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

int isComplete()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (puzzle[i][j] == 0)
                return 0;
        }
    }
    return 1;
}
