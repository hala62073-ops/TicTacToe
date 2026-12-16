# Tic-Tac-Toe AI Game

## Project Overview
Tic-Tac-Toe is a C++ game where a human player competes against an AI computer opponent. The AI supports two difficulty levels: Easy and Unbeatable.

The project demonstrates the use of arrays, game-state evaluation, recursion, and the Minimax algorithm.

## Features
- Player vs Computer gameplay.
- 3×3 game board.
- Easy Mode: the computer selects a random available move.
- Unbeatable Mode: the computer uses the Minimax algorithm to choose its move.
- Win and draw detection.
- Score tracking for the player, computer, and draws.
- Replay and restart functionality.
- Console interface with colored output.

## Technologies Used
- C++
- C++ Standard Library
- Minimax Algorithm
- Recursion
- Two-dimensional arrays

## How to Compile and Run

### Requirements
- A C++ compiler such as G++.
- C++17 support.

### Compile
Open the project folder in the terminal and run:

```bash
g++ -std=c++17 main.cpp -o game.exe
```

### Run
On Windows PowerShell:

```powershell
.\game.exe
```

Or in the MSYS2 UCRT64 terminal:

```bash
./game.exe
```

## How to Play
1. Start the game.
2. Choose a difficulty level.
3. Select an available position on the 3×3 board.
4. The computer makes its move.
5. The first player to place three matching symbols in a horizontal, vertical, or diagonal line wins.
6. If all positions are filled and nobody wins, the game ends in a draw.

## AI Algorithm
The project uses two approaches for computer moves:

- **Easy Mode:** selects a random available position.
- **Unbeatable Mode:** uses the recursive Minimax algorithm to evaluate possible moves and select the best one.

Minimax evaluates possible game outcomes to help the computer avoid losing.

## Project Structure

```text
TicTacToe/
│
├── main.cpp
├── game.exe
│
└── WebVersion/
    ├── game.cpp
    ├── game.js
    ├── game.wasm
    ├── index.html
    ├── style.css
    └── script.js
```

## Web Version (Optional)
The project also includes a browser-based interface connected to the C++ game engine through WebAssembly.

To run the web version:

1. Open a terminal inside the `WebVersion` folder.
2. Run:

```bash
python -m http.server 8000
```

3. Open the following address in your browser:

```text
http://localhost:8000
```

## Project Goal
The goal of this project is to demonstrate how search algorithms and artificial intelligence can be applied to a simple interactive game using C++.