#include <iostream>
#include <vector>
#include <random>
#include <limits>
#include <cctype>
#include <string>
#include <algorithm>

using namespace std;

// ===============================
// NEON COLORS
// ===============================

const string PURPLE = "\033[95m";
const string CYAN = "\033[96m";
const string WHITE = "\033[97m";
const string RESET = "\033[0m";

// ===============================
// CHECK EMPTY CELLS
// ===============================

bool isMovesLeft(char board[3][3])
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] != 'X' &&
                board[row][col] != 'O')
            {
                return true;
            }
        }
    }

    return false;
}

// ===============================
// CHECK WINNER
// ===============================

char checkWinner(char board[3][3])
{
    // Rows
    for (int row = 0; row < 3; row++)
    {
        if (board[row][0] == board[row][1] &&
            board[row][1] == board[row][2])
        {
            if (board[row][0] == 'X' ||
                board[row][0] == 'O')
            {
                return board[row][0];
            }
        }
    }

    // Columns
    for (int col = 0; col < 3; col++)
    {
        if (board[0][col] == board[1][col] &&
            board[1][col] == board[2][col])
        {
            if (board[0][col] == 'X' ||
                board[0][col] == 'O')
            {
                return board[0][col];
            }
        }
    }

    // Main diagonal
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        if (board[0][0] == 'X' || board[0][0] == 'O')
        {
            return board[0][0];
        }
    }

    // Other diagonal
    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        if (board[0][2] == 'X' || board[0][2] == 'O')
        {
            return board[0][2];
        }
    }

    // Draw
    if (!isMovesLeft(board))
    {
        return 'D';
    }

    return '\0';
}

// ===============================
// DISPLAY BOARD
// ===============================

void displayBoard(char board[3][3])
{
    cout << "\n";
    cout << PURPLE << "          TIC TAC TOE\n\n" << RESET;

    for (int row = 0; row < 3; row++)
    {
        cout << "          ";

        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == 'X')
            {
                cout << PURPLE << "X" << RESET;
            }
            else if (board[row][col] == 'O')
            {
                cout << CYAN << "O" << RESET;
            }
            else
            {
                cout << WHITE << board[row][col] << RESET;
            }

            if (col < 2)
            {
                cout << "   |   ";
            }
        }

        cout << "\n";

        if (row < 2)
        {
            cout << "        -------------------\n";
        }
    }

    cout << "\n";
}

// ===============================
// PLAYER MOVE
// ===============================

void playerMove(char board[3][3])
{
    int position;

    while (true)
    {
        cout << PURPLE << "Choose a position (1-9): "
             << RESET;

        if (!(cin >> position))
        {
            cout << "Invalid input! Enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        if (position < 1 || position > 9)
        {
            cout << "Choose a number between 1 and 9.\n";
            continue;
        }

        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O')
        {
            cout << "This position is already taken!\n";
            continue;
        }

        board[row][col] = 'X';

        break;
    }
}

// ===============================
// EASY MODE - RANDOM MOVE
// ===============================

void randomMove(char board[3][3])
{
    vector<pair<int, int>> emptyCells;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] != 'X' &&
                board[row][col] != 'O')
            {
                emptyCells.push_back({row, col});
            }
        }
    }

    if (emptyCells.empty())
    {
        return;
    }

    static random_device rd;
    static mt19937 generator(rd());

    uniform_int_distribution<int> distribution(
        0, static_cast<int>(emptyCells.size()) - 1
    );

    int choice = distribution(generator);

    int row = emptyCells[choice].first;
    int col = emptyCells[choice].second;

    board[row][col] = 'O';
}

// ===============================
// MINIMAX ALGORITHM
// ===============================

int minimax(char board[3][3], bool isMax, int depth)
{
    char result = checkWinner(board);

    // Computer wins
    if (result == 'O')
    {
        return 10 - depth;
    }

    // Player wins
    if (result == 'X')
    {
        return depth - 10;
    }

    // Draw
    if (result == 'D')
    {
        return 0;
    }

    // Maximizing player: Computer
    if (isMax)
    {
        int bestScore = -1000;

        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 3; col++)
            {
                if (board[row][col] != 'X' &&
                    board[row][col] != 'O')
                {
                    char oldValue = board[row][col];

                    board[row][col] = 'O';

                    int score = minimax(board, false, depth + 1);

                    board[row][col] = oldValue;

                    bestScore = max(bestScore, score);
                }
            }
        }

        return bestScore;
    }

    // Minimizing player: Human
    else
    {
        int bestScore = 1000;

        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 3; col++)
            {
                if (board[row][col] != 'X' &&
                    board[row][col] != 'O')
                {
                    char oldValue = board[row][col];

                    board[row][col] = 'X';

                    int score = minimax(board, true, depth + 1);

                    board[row][col] = oldValue;

                    bestScore = min(bestScore, score);
                }
            }
        }

        return bestScore;
    }
}

// ===============================
// FIND BEST COMPUTER MOVE
// ===============================

void bestMove(char board[3][3])
{
    int bestScore = -1000;

    int bestRow = -1;
    int bestCol = -1;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] != 'X' &&
                board[row][col] != 'O')
            {
                char oldValue = board[row][col];

                board[row][col] = 'O';

                int score = minimax(board, false, 0);

                board[row][col] = oldValue;

                if (score > bestScore)
                {
                    bestScore = score;

                    bestRow = row;
                    bestCol = col;
                }
            }
        }
    }

    if (bestRow != -1)
    {
        board[bestRow][bestCol] = 'O';
    }
}

// ===============================
// CHOOSE DIFFICULTY
// ===============================

int chooseDifficulty()
{
    string choice;

    cout << CYAN << "\nChoose Difficulty:\n" << RESET;

    cout << "1. Easy - Random Moves\n";
    cout << "2. Unbeatable - Minimax AI\n";

    while (true)
    {
        cout << "Your choice: ";
        cin >> choice;

        for (char &ch : choice)
        {
            ch = tolower(static_cast<unsigned char>(ch));
        }

        if (choice == "1" || choice == "easy")
        {
            return 1;
        }

        if (choice == "2" || choice == "unbeatable")
        {
            return 2;
        }

        cout << "Invalid choice! Enter 1, 2, Easy or Unbeatable.\n";
    }
}

// ===============================
// MAIN FUNCTION
// ===============================

int main()
{
    char playAgain = 'Y';

    // Scoreboard
    int playerWins = 0;
    int computerWins = 0;
    int draws = 0;

    while (tolower(static_cast<unsigned char>(playAgain)) == 'y')
    {
        // Initialize board
        char board[3][3] = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        cout << PURPLE;
        cout << "\n================================\n";
        cout << "          TIC TAC TOE\n";
        cout << "================================\n";
        cout << RESET;

        cout << "You are: " << PURPLE << "X" << RESET << "\n";
        cout << "Computer is: " << CYAN << "O" << RESET << "\n";

        int difficulty = chooseDifficulty();

        char result = '\0';

        // Game loop
        while (result == '\0')
        {
            displayBoard(board);

            // Player turn
            playerMove(board);

            result = checkWinner(board);

            if (result != '\0')
            {
                break;
            }

            // Computer turn
            cout << CYAN << "\nComputer is thinking...\n" << RESET;

            if (difficulty == 1)
            {
                randomMove(board);
            }
            else
            {
                bestMove(board);
            }

            result = checkWinner(board);
        }

        // Final board
        displayBoard(board);

        // Update scoreboard
        if (result == 'X')
        {
            playerWins++;

            cout << PURPLE << "Congratulations! You Win!\n"
                 << RESET;
        }
        else if (result == 'O')
        {
            computerWins++;

            cout << CYAN << "Computer Wins!\n" << RESET;
        }
        else
        {
            draws++;

            cout << WHITE << "It's a Draw!\n" << RESET;
        }

        // Display scoreboard
        cout << "\n";
        cout << PURPLE << "========== SCOREBOARD ==========\n"
             << RESET;

        cout << PURPLE << "Player Wins: " << playerWins
             << RESET << "\n";

        cout << CYAN << "Computer Wins: " << computerWins
             << RESET << "\n";

        cout << WHITE << "Draws: " << draws
             << RESET << "\n";

        cout << "================================\n";

        cout << "\nPlay again? (Y/N): ";
        cin >> playAgain;
    }

    // Final results
    cout << PURPLE << "\n========== FINAL RESULTS ==========\n"
         << RESET;

    cout << "Player Wins: " << playerWins << "\n";
    cout << "Computer Wins: " << computerWins << "\n";
    cout << "Draws: " << draws << "\n";

    cout << PURPLE << "\nThanks for playing!\n" << RESET;

    return 0;
}
