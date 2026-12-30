# 🎯 Number Guessing Game in C

A console-based Number Guessing Game developed in C that challenges players to guess a randomly generated number within a selected range.

The game includes multiple difficulty levels, a scoring system, player profiles, persistent game history, input validation, a global leaderboard, and guess tracking.

This project was built to strengthen my understanding of C programming concepts such as loops, conditional statements, functions, structures, file handling, string manipulation, and input validation.


## ✨ Features

- Player profile system using unique usernames
- Three difficulty levels: Easy, Medium, and Hard
- Multiple number ranges: 1–100, 1–500, and 1–1000
- Random number generation for every game
- High and low hints after each valid guess
- Input validation for invalid and out-of-range entries
- Scoring system based on difficulty and remaining chances
- Persistent game history using file handling
- Player statistics including games played, wins, losses, highest score, and total guesses
- Global leaderboard with player rankings and win percentages
- Option to play multiple games in a single session


## 🚀 How to Compile and Run

### Prerequisites

Make sure you have a C compiler such as GCC installed on your system.

### 1. Clone the repository

```bash
git clone https://github.com/Kashika-18/Number-Guessing-Game.git
```

### 2. Open the project directory

```bash
cd Number-Guessing-Game
```

### 3. Compile the program

```bash
gcc number_guessing_game_v2.c -o game
```

### 4. Run the program

On Windows PowerShell:

```powershell
.\game
```

On Linux/macOS:

```bash
./game
```

## 🎮 How to Play

1. Enter a username to create or access a player profile.
2. Select **Start New Game** from the main menu.
3. Choose a difficulty level:
   - Easy — 15 chances
   - Medium — 10 chances
   - Hard — 5 chances
4. Choose a number range:
   - 1–100
   - 1–500
   - 1–1000
5. Enter guesses until you find the randomly generated number or run out of chances.
6. The game provides **TOO HIGH** and **TOO LOW** hints after valid guesses.
7. Invalid or out-of-range inputs do not consume a chance.
8. After each game, the result and statistics are saved to the player's game history.

## 🏆 Scoring System

| Difficulty | Base Score |
|------------|-----------:|
| Easy | 100 |
| Medium | 200 |
| Hard | 300 |

For every remaining chance after a win, the player receives a **10-point bonus**.

**Final Score = Base Score + (Remaining Chances × 10)**

A lost game receives a score of **0**.


## 🧠 C Concepts Used

- Variables and data types
- Conditional statements (`if`, `else if`, `else`)
- Loops (`while`, `do-while`, `for`)
- Functions
- Arrays and strings
- Structures (`struct`)
- Random number generation using `rand()` and `srand()`
- File handling using `fopen()`, `fprintf()`, `fgets()`, and `fclose()`
- String functions such as `strcmp()`, `strstr()`, `strncmp()`, and `strlen()`
- Input validation using `strtol()`, `errno`, and `endptr`
- Formatted input and output using `printf()`, `sscanf()`, and format specifiers


## 📁 Project Structure

```text
Number-Guessing-Game/
├── number_guessing_game_v2.c   # Main C source code
├── README.md                    # Project documentation
├── .gitignore                   # Files excluded from Git tracking
└── .gitattributes              # Git configuration

```

The `game_history.txt` file is generated locally while playing and stores game records. It is not required to run the project for the first time.

## 🌱 What I Learned

While building this project, I practiced breaking a larger program into smaller logical parts and applying core C concepts in a practical project.

I learned how to validate user input, store and retrieve data using files, manage player information using structures, calculate statistics from saved records, and debug compilation and logical errors.

I also learned the basic Git and GitHub workflow for reviewing changes, staging files, creating meaningful commits, and pushing updates to a remote repository.