
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

int main()
{
    int choice;
    int highScore = 0;
    char filename[] = "highscore.txt";

    // LOAD HIGH SCORE
    FILE *file = fopen(filename, "r");

    if (file != NULL)
    {
        fscanf(file, "%d", &highScore);
        fclose(file);
    }

    srand(time(NULL));

    do
    {
        // MAIN MENU
        system("cls");

        printf("\n================================\n");
        printf("       CAR RACING GAME 🚘\n");
        printf("================================\n");
        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Exit\n");
        printf("\nHigh Score: %d\n", highScore);

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        // START GAME
        if (choice == 1)
        {
            int difficulty;
            int speed;

            // DIFFICULTY SELECTION
            printf("\n==========================\n");
            printf("    SELECT DIFFICULTY\n");
            printf("==========================\n");
            printf("1. Easy\n");
            printf("2. Medium\n");
            printf("3. Hard\n");

            printf("Enter difficulty: ");
            scanf("%d", &difficulty);

            if (difficulty == 1)
                speed = 2;
            else if (difficulty == 2)
                speed = 4;
            else if (difficulty == 3)
                speed = 6;
            else
            {
                printf("Invalid difficulty!\n");
                Sleep(1000);
                continue;
            }

            int player = 1;
            char move;
            int running = 1;
            int enemy = rand() % 3;
            int enemyRow = 0;
            int score = 0;
            int newRecord = 0;

            Beep(700, 150);
            Beep(900, 150);

            while (running == 1)
            {
                for (int step = 0; step < speed; step++)
                {
                    if (_kbhit())
                    {
                        move = _getch();

                        // MOVE LEFT
                        if ((move == 'a' || move == 'A') && player > 0)
                        {
                            player--;
                            Beep(800, 60);
                        }

                        // MOVE RIGHT
                        else if ((move == 'd' || move == 'D') && player < 2)
                        {
                            player++;
                            Beep(800, 60);
                        }

                        // PAUSE
                        else if (move == 'p' || move == 'P')
                        {
                            system("cls");

                            Beep(500, 150);

                            printf("\n==========================\n");
                            printf("        GAME PAUSED\n");
                            printf("==========================\n");
                            printf("\nPress any key to resume...");

                            _getch();

                            Beep(700, 150);
                        }

                        // QUIT
                        else if (move == 'q' || move == 'Q')
                        {
                            running = 0;
                            break;
                        }
                    }

                    if (running == 0)
                        break;

                    int oldenemyRow = enemyRow;
                    enemyRow++;

                    // COLLISION
                    if (oldenemyRow <= 14 && enemyRow >= 14 && enemy == player)
                    {
                        running = 0;
                        Beep(300, 500);
                        break;
                    }

                    // ENEMY RESET AND SCORE
                    if (enemyRow > 14)
                    {
                        enemyRow = 0;
                        score++;
                        enemy = rand() % 3;
                    }

                    // CLEAR SCREEN
                    system("cls");

                    printf("Score: %d\n", score);
                    printf("High Score: %d\n", highScore);

                    // PRINT ROAD
                    for (int i = 0; i < 15; i++)
                    {
                        printf("|");

                        for (int lane = 0; lane < 3; lane++)
                        {
                            if (i == enemyRow && lane == enemy)
                                printf("\t🚗\t");

                            else if (i == 14 && lane == player)
                                printf("\t🚘\t");

                            else
                                printf("\t   \t");

                            printf("|");
                        }

                        printf("\n");
                    }

                    Sleep(500);
                }
            }

            // UPDATE HIGH SCORE
            if (score > highScore)
            {
                highScore = score;
                newRecord = 1;

                FILE *saveFile = fopen(filename, "w");

                if (saveFile != NULL)
                {
                    fprintf(saveFile, "%d", highScore);
                    fclose(saveFile);
                }
            }

            // GAME OVER
            system("cls");

            printf("\n================================\n");
            printf("          GAME OVER!\n");
            printf("================================\n");

            printf("\n       YOUR SCORE: %d\n", score);
            printf("       HIGH SCORE: %d\n", highScore);

            if (newRecord == 1)
            {
                printf("\n    *** NEW RECORD! ***\n");

                Beep(600, 150);
                Beep(800, 150);
                Beep(1000, 300);
            }

            printf("\n================================\n");
            printf("       Thanks for playing!\n");
            printf("================================\n");

            printf("\nPress any key to return to menu...");
            _getch();
        }

        // INSTRUCTIONS
        else if (choice == 2)
        {
            system("cls");

            printf("\n========== INSTRUCTIONS ==========\n");
            printf("A = Move Left\n");
            printf("D = Move Right\n");
            printf("P = Pause Game\n");
            printf("Q = Quit Game\n");
            printf("\nAvoid enemy cars 🚗\n");
            printf("Drive your car 🚘\n");
            printf("Earn points by avoiding enemies.\n");

            printf("\nDIFFICULTY:\n");
            printf("Easy = Speed 2\n");
            printf("Medium = Speed 4\n");
            printf("Hard = Speed 6\n");

            printf("\nPress any key to return...");
            _getch();
        }

        // EXIT
        else if (choice == 3)
        {
            printf("\nGoodbye! 🚘\n");
        }

        // INVALID CHOICE
        else
        {
            printf("\nInvalid choice!\n");
            Sleep(1000);
        }

    } while (choice != 3);

    return 0;
}
