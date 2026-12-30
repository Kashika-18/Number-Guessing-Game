// NUMBER GUESSING GAME

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
int generate_number(int max) {
    int number;
    number = rand() % max + 1;
    return number;
}

struct Player {
    char username[50];
    int highestScore;
    int totalGames;
    int totalWins;
    int totalLosses;
    int totalGuesses;
};

int main() {
    int number;
    int ch;
    int guess;
    long guessValue;
    char playAgain;
    char username[50];
    int difficulty;
    int max, range, result;
    int menuChoice;
    long menuValue;
    char input[50];
    char *endptr;
    int running = 1;
    int totalGames;
    int totalWins;
    int totalLosses;
    int highestScore;
    int savedScore;
    int savedGuesses;
    char line[200];
    char searchKey[100];
    struct Player players[100];
    int playerCount = 0;
    int totalGuesses;

    srand(time(NULL));
    
    printf("===== PLAYER PROFILE =====\n");
    printf("Enter your username: ");
    if (scanf("%49s", username) != 1) {
        printf("Error reading username!\n");
        return 1;
    }
    while (getchar() != '\n');

    printf("\nWelcome, %s!\n", username);

    printf("\n========== GAME RULES ==========\n");
    printf("1. Select your difficulty level.\n");
    printf("2. Select your number range.\n");
    printf("3. Guess the randomly generated number.\n");
    printf("4. You will receive hints: TOO HIGH or TOO LOW.\n");
    printf("5. Every wrong valid guess costs one chance.\n");
    printf("6. Invalid and out-of-range guesses do not cost chances.\n");
    printf("7. Guess correctly before running out of chances to win.\n");
    printf("8. Your game history will be saved in your profile.\n");

    printf("\n========== MARKING SYSTEM ==========\n");
    printf("EASY   : 100 base points\n");
    printf("MEDIUM : 200 base points\n");
    printf("HARD   : 300 base points\n");
    printf("BONUS  : 10 points for every remaining chance.\n");
    printf("LOSS   : 0 points.\n");
    printf("====================================\n");
    
    while (running == 1) {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Start New Game\n");
        printf("2. View Game History\n");
        printf("3. View Player Profile\n");
        printf("4. View Global Leaderboard\n");
        printf("5. Exit Game\n");
    
    do {
        printf("Enter your choice (1-5): ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input!\n");
            return 1;
        }

        if (strchr(input, '\n') == NULL) {
            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("Input is too long! Please try again.\n");
            menuChoice = 0;
            continue;
        }

        errno = 0;
        menuValue = strtol(input, &endptr, 10);

        while (isspace((unsigned char)*endptr)) {
            endptr++;
        }

        if (endptr == input || *endptr != '\0' ||
            errno == ERANGE || menuValue < INT_MIN || menuValue > INT_MAX) {
            printf("Please enter a valid number!\n");
            menuChoice = 0;
        } else {
            menuChoice = (int)menuValue;

            if (menuChoice < 1 || menuChoice > 5) {
                printf("Invalid choice! Please try again.\n");
            }
        }

    } while (menuChoice < 1 || menuChoice > 5);

    if (menuChoice == 5) {
        printf("\nThank you for playing, %s!\n", username);
        running = 0;
    }else if (menuChoice == 2) {
        FILE *readFile;
        int found = 0;

        readFile = fopen("game_history.txt", "r");

        snprintf(searchKey, sizeof(searchKey), "Username: %s |", username);

        if (readFile == NULL) {
            printf("\nNo game history found yet!\n");
        }
        else {
            printf("\n--- YOUR GAME HISTORY ---\n");

            while (fgets(line, sizeof(line), readFile) != NULL) {
                if (strncmp(line, searchKey, strlen(searchKey)) == 0) {
                    printf("%s", line);
                    found = 1;
                }
            }

            if (found == 0) {
                printf("No games found for %s.\n", username);
            }

            fclose(readFile);
        }
    }
    else if (menuChoice == 4) {
        FILE *leaderboardFile;

        leaderboardFile = fopen("game_history.txt", "r");

        if (leaderboardFile == NULL) {
            printf("No game history found yet!\n");
        } else {
            char playerName[50];
            char *scorePosition;
            int currentScore;
            char *guessPosition;
            int currentGuesses;
            float winPercentage;
            int i;
            int foundPlayer;
            char *resultPosition;
            playerCount = 0;
            while (fgets(line, sizeof(line), leaderboardFile) != NULL) {
                if (sscanf(line, "Username: %49s", playerName) != 1) {
                    continue;
                }
                scorePosition = strstr(line, "Score:");
                guessPosition = strstr(line, "Guesses:");

                if (scorePosition == NULL ||
                    sscanf(scorePosition + 6, "%d", &currentScore) != 1) {
                    continue;
                }
                if (guessPosition != NULL) {
                    if (sscanf(guessPosition + 8, "%d", &currentGuesses) != 1) {
                        currentGuesses = 0;
                    }
                } else {
                    currentGuesses = 0;
                }
                resultPosition = strstr(line, "Result:");
                foundPlayer = 0;

                for (i = 0; i < playerCount; i++) {
                    if (strcmp(players[i].username, playerName) == 0) {
                        foundPlayer = 1;
                        break;
                    }
                }
                if (foundPlayer == 1) {
                    players[i].totalGames++;
                    players[i].totalGuesses += currentGuesses;
                    if (resultPosition != NULL &&
                        strstr(resultPosition, "Result: Won") != NULL) {
                        players[i].totalWins++;
                    }else if (resultPosition != NULL &&
                        strstr(resultPosition, "Result: Lost") != NULL) {
                        players[i].totalLosses++;
                    }

                    if (currentScore > players[i].highestScore) {
                        players[i].highestScore = currentScore;
                    }
                }
                else if (playerCount < 100) {
                    snprintf(players[playerCount].username,
                    sizeof(players[playerCount].username),
                    "%s", playerName);

                    players[playerCount].highestScore = currentScore;
                    players[playerCount].totalGames = 1;
                    players[playerCount].totalWins = 0;
                    players[playerCount].totalLosses = 0;
                    players[playerCount].totalGuesses = currentGuesses;
                    
                    if (resultPosition != NULL &&
                        strstr(resultPosition, "Result: Won") != NULL) {
                        players[playerCount].totalWins++;
                    }else if (resultPosition != NULL &&
                        strstr(resultPosition, "Result: Lost") != NULL) {
                        players[playerCount].totalLosses++;
                    }
                    playerCount++;
                }
            }
            fclose(leaderboardFile);
            int j;
            struct Player temp;
            for (i = 0; i < playerCount - 1; i++) {
                for (j = 0; j < playerCount - i - 1; j++) {

                    if (players[j].highestScore < players[j + 1].highestScore ||
                    (players[j].highestScore == players[j + 1].highestScore &&
                    players[j].totalGames > players[j + 1].totalGames)){
                        temp = players[j];
                        players[j] = players[j + 1];
                        players[j + 1] = temp;
                    }
                }
            }
            printf("\n========== GLOBAL LEADERBOARD ==========\n");
            if (playerCount == 0) {
                printf("No player records found!\n");
            } else {
                printf("\nRank   Username        Highest Score   Games   Wins   Losses   Guesses   Win %%\n");
                printf("-------------------------------------------------------------------------------\n");
                for (i = 0; i < playerCount; i++) {
                    winPercentage = (float)players[i].totalWins /
                                    players[i].totalGames * 100;
                    printf("%-6d %-15s %-15d %-8d %-6d %-8d %-9d %.2f%%\n",
                    i + 1,
                    players[i].username,
                    players[i].highestScore,
                    players[i].totalGames,
                    players[i].totalWins,
                    players[i].totalLosses,
                    players[i].totalGuesses,
                    winPercentage);
                }
            }
        }
    }
    else if (menuChoice == 3) {
        FILE *profileFile;
        int found = 0;
        totalGames = 0;
        totalWins = 0;
        totalLosses = 0;
        highestScore = 0;
        totalGuesses = 0;
        profileFile = fopen("game_history.txt", "r");

        if (profileFile == NULL) {
            printf("\nNo game history found yet!\n");
        }
        else {
            printf("\n===== PLAYER PROFILE =====\n");
            printf("Username: %s\n", username);
            snprintf(searchKey, sizeof(searchKey), "Username: %s |", username);

            while (fgets(line, sizeof(line), profileFile) != NULL) {
                if (strncmp(line, searchKey, strlen(searchKey)) == 0) {
                    totalGames++;
                    found = 1;
                    char *scorePosition = strstr(line, "Score:");
                    char *guessPosition = strstr(line, "Guesses:");

                    if (scorePosition != NULL) {
                        if (sscanf(scorePosition + 6, "%d", &savedScore) == 1) {
                            if (savedScore > highestScore) {
                                highestScore = savedScore;
                            }
                        }
                    }
                    if (guessPosition != NULL) {
                        if (sscanf(guessPosition + 8, "%d", &savedGuesses) == 1) {
                            totalGuesses += savedGuesses;
                        }
                    }
                    if (strstr(line, "Result: Won") != NULL) {
                        totalWins++;
                    }else if (strstr(line, "Result: Lost") != NULL) {
                        totalLosses++;
                    }
                }
            }
            
            if (found == 0) {
                printf("No games found for %s.\n", username);
            }else {
                printf("Total Games Played: %d\n", totalGames);
                printf("Total Wins: %d\n", totalWins);
                printf("Total Losses: %d\n", totalLosses);
                printf("Total Guesses: %d\n", totalGuesses);
                printf("Highest Score: %d\n", highestScore);
            }
            fclose(profileFile);
        }
    }
    else if (menuChoice == 1) {
        do { 
            int chance;
            int won = 0;
            int score = 0;
            int gameGuesses = 0;

            FILE *historyFile;
            

            printf("\n===== SELECT DIFFICULTY =====\n");
            printf("1. Easy   (15 chances)\n");
            printf("2. Medium (10 chances)\n");
            printf("3. Hard   (5 chances)\n");

            do {
            printf("Enter your choice (1-3): ");

            if (fgets(input, sizeof(input), stdin) == NULL) {
                printf("Error reading input!\n");
                return 1;
            }

            if (strchr(input, '\n') == NULL) {
                    if ((ch = getchar()) != '\n' && ch != EOF) {
                    while ((ch = getchar()) != '\n' && ch != EOF);

                    printf("Input is too long! Please try again.\n");
                    difficulty = 0;
                    continue;
                }
            }

            errno = 0;
            menuValue = strtol(input, &endptr, 10);

            while (isspace((unsigned char)*endptr)) {
                endptr++;
            }

            if (endptr == input || *endptr != '\0' ||
                errno == ERANGE || menuValue < INT_MIN || menuValue > INT_MAX) {
                printf("Please enter a valid number!\n");
                difficulty = 0;
            }
            else {
                difficulty = (int)menuValue;

                if (difficulty < 1 || difficulty > 3) {
                    printf("Invalid choice! Please try again.\n");
                }
            }

    } while (difficulty < 1 || difficulty > 3);

        if (difficulty == 1) {
            chance = 15;
            score = 100;
        }
        else if (difficulty == 2) {
            chance = 10;
            score = 200;
        }
        else if (difficulty == 3) {
            chance = 5;
            score = 300;
        }
             
        printf("\n===== SELECT NUMBER RANGE =====\n");
        printf("1. 1 - 100\n");
        printf("2. 1 - 500\n");
        printf("3. 1 - 1000\n");

        do {
        printf("Enter your choice (1-3): ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input!\n");
            return 1;
        }

        if (strchr(input, '\n') == NULL) {
            if ((ch = getchar()) != '\n' && ch != EOF) {
                while ((ch = getchar()) != '\n' && ch != EOF);

                printf("Input is too long! Please try again.\n");
                range = 0;
                continue;
            }
        }

        errno = 0;
        menuValue = strtol(input, &endptr, 10);

        while (isspace((unsigned char)*endptr)) {
            endptr++;
        }

        if (endptr == input || *endptr != '\0' ||
            errno == ERANGE || menuValue < INT_MIN || menuValue > INT_MAX) {
            printf("Please enter a valid number!\n");
            range = 0;
        }
        else {
            range = (int)menuValue;

            if (range < 1 || range > 3) {
                printf("Invalid choice! Please try again.\n");
            }
        }

    } while (range < 1 || range > 3);

        if (range == 1) {
            max = 100;
        }else if (range == 2) {
            max = 500;
        }else if (range == 3) {
            max = 1000;
        }

        number = generate_number(max);
        printf("\nYou have %d chances to guess the number.\n", chance);

        while (chance > 0 && won == 0) {
            printf("Enter guess = ");

            if (fgets(input, sizeof(input), stdin) == NULL) {
                printf("Error reading input!\n");
                return 1;
            }

            if (strchr(input, '\n') == NULL) {
                if ((ch = getchar()) != '\n' && ch != EOF) {
                    while ((ch = getchar()) != '\n' && ch != EOF);

                    printf("Input is too long! Please try again.\n");
                    continue;
                }
            }

            errno = 0;
            guessValue = strtol(input, &endptr, 10);

            if (endptr == input) {
                printf("Please enter a valid number!\n");
                continue;
            }

            while (isspace((unsigned char)*endptr)) {
                endptr++;
            }

            if (*endptr != '\0' || errno == ERANGE ||
                guessValue > INT_MAX || guessValue < INT_MIN) {

                printf("Please enter a valid number!\n");
                continue;
            }

            guess = (int)guessValue;

            if (guess > max || guess < 1) {
                printf("Out Of Range!! Enter a number between 1 and %d.\n\n", max);
            } else {
                gameGuesses++;

                if (guess > number)  {
                    printf("TOO HIGH!!\n\n");
                    chance--;
                    printf("Chances left = %d\n", chance);
                } else if(guess < number) {
                    printf("TOO LOW!!\n\n");
                    chance--;
                    printf("Chances left = %d\n", chance);
                } else {
                    printf("CORRECT ANSWER!!\n");
                    won = 1;
                }
            } 
        }
    if (won == 1) {
        printf("YOU WON! CONGRATULATIONS!\n");

        score = score + (chance * 10);
        printf("Your score = %d\n", score);
        result = 1;
    }
    
    if (won == 0) {
            printf("\nYOU LOST! BETTER LUCK NEXT TIME!\n\n");
            printf("The Correct answer is %d\n", number);
            result = 0;
            score = 0;
        }
    historyFile = fopen("game_history.txt", "a");

    if (historyFile == NULL) {
        printf("Error opening history file!\n");
        return 1;
    }
    if (fprintf(historyFile, "Username: %s | Difficulty: %d | Range: 1-%d | Result: %s | Score: %d | Guesses: %d\n",
        username, difficulty, max, result == 1 ? "Won" : "Lost", score,gameGuesses) < 0) {

        printf("Error saving game history!\n");

    }
    if (fclose(historyFile) == EOF) {
        printf("Error closing history file!\n");
    }
    
    do {
        printf("Do you want to play again? (y/n): ");
        if (scanf(" %c", &playAgain) != 1) {
            printf("Error reading input!\n");
            return 1;
        }
        while (getchar() != '\n');
        if (playAgain != 'y' && playAgain != 'Y' &&
            playAgain != 'n' && playAgain != 'N') {
            printf("Invalid input! Enter y or n.\n");
        }

    } while (playAgain != 'y' && playAgain != 'Y' &&
        playAgain != 'n' && playAgain != 'N');
        } while (playAgain == 'y' || playAgain == 'Y');
    }
    }
    
    return 0;
}