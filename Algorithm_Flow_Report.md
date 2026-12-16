# Tic-Tac-Toe AI Game
## Algorithm Flow Explanation Report

### 1. Introduction
This report explains the algorithms and program logic used in the Tic-Tac-Toe AI game implemented in C++.

The game allows a human player to compete against a computer opponent with two difficulty levels: Easy and Unbeatable.

### 2. Board Representation
The game board is represented using a two-dimensional array with 3 rows and 3 columns.

```cpp
char board[3][3];
```

Each cell stores one of the following:
- X: Human player's symbol.
- O: Computer's symbol.
- Empty: Available position.

### 3. Checking the Game State
After every move, the program checks whether a player has won or whether the board is full.

The winning conditions include:
- Three matching symbols in any row.
- Three matching symbols in any column.
- Three matching symbols in either diagonal.

If no winning condition is found and all cells are occupied, the result is a draw.

### 4. Easy Mode Algorithm
In Easy Mode, the computer chooses a random empty cell.

**Steps:**
1. Find all available cells.
2. Select one available cell randomly.
3. Place O in the selected cell.
4. Check the game result.

### 5. Minimax Algorithm
In Unbeatable Mode, the computer uses the Minimax algorithm.

Minimax is a recursive decision-making algorithm used in two-player games. It evaluates possible future moves to find the best move for the computer.

**Scoring System:**
- +10: Computer wins.
- -10: Human player wins.
- 0: Draw.

**How Minimax Works:**
1. Check whether the current game state is a win, loss, or draw.
2. If the game is over, return its score.
3. If it is the computer's turn, maximize the score.
4. If it is the human player's turn, minimize the score.
5. Explore the available moves recursively.
6. Undo each temporary move after evaluating it.
7. Choose the move with the highest possible score for the computer.

### 6. Recursion
The Minimax algorithm uses recursion because each possible move creates a new game state.

The function calls itself to evaluate future moves until it reaches a terminal state (win, loss, or draw).

### 7. Algorithm Flow
The general game flow is:

1. Start the game.
2. Initialize the board.
3. Display the board.
4. Read the player's move.
5. Validate the move.
6. Update the board.
7. Check for a winner or draw.
8. If the game is not over, let the computer choose a move.
9. Use Random selection in Easy Mode or Minimax in Unbeatable Mode.
10. Update the board and check the result again.
11. Repeat until the game ends.
12. Display the final result.

### 8. Conclusion
The project demonstrates how recursion, arrays, game-state evaluation, and the Minimax algorithm can be combined to build an AI opponent for Tic-Tac-Toe using C++.