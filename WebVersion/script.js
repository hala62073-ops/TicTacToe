
let game;
let playerScore = 0;
let computerScore = 0;
let drawScore = 0;
let gameFinished = false;

const cells = document.querySelectorAll(".cell");
const statusText = document.getElementById("status");
const difficultySelect = document.getElementById("difficulty");

const playerScoreText = document.getElementById("player-score");
const computerScoreText = document.getElementById("computer-score");
const drawScoreText = document.getElementById("draw-score");

const restartButton = document.getElementById("restart");

// Wait until the C++ WebAssembly module is ready
createTicTacToeModule().then((Module) => {

    game = new Module.TicTacToe();

    game.setDifficulty(Number(difficultySelect.value));

    statusText.textContent = "Your Turn (X)";

    updateBoard();

}).catch((error) => {

    console.error("Failed to load C++ game:", error);
    statusText.textContent = "Error loading game. Check console.";

});


// Update the board using data from C++
function updateBoard() {

    if (!game) return;

    const board = game.getBoard();

    cells.forEach((cell, index) => {

        const value = board[index];

        cell.textContent = value === "X" || value === "O" ? value : "";

        cell.classList.remove("x", "o");

        if (value === "X") {
            cell.classList.add("x");
        }

        if (value === "O") {
            cell.classList.add("o");
        }

        cell.disabled =
            value === "X" ||
            value === "O" ||
            gameFinished;

    });

}


// Handle player's move
function handlePlayerMove(index) {

    if (!game || gameFinished) return;

    const success = game.playerMove(index);

    if (!success) return;

    updateBoard();

    if (game.isGameOver()) {
        finishGame();
        return;
    }

    statusText.textContent = "Computer Thinking...";

    cells.forEach(cell => cell.disabled = true);

    // Let C++ calculate the computer's move
    setTimeout(() => {

        game.computerMove();

        updateBoard();

        if (game.isGameOver()) {
            finishGame();
        } else {
            statusText.textContent = "Your Turn (X)";
        }

    }, 400);

}


// Check the result
function finishGame() {

    gameFinished = true;

    const result = game.getWinner();

    if (result === "X") {

        playerScore++;
        statusText.textContent = "You Win! 🎉";

    } else if (result === "O") {

        computerScore++;
        statusText.textContent = "Computer Wins!";

    } else if (result === "Draw") {

        drawScore++;
        statusText.textContent = "It's a Draw!";

    }

    updateScores();
    updateBoard();

}


// Update scoreboard
function updateScores() {

    playerScoreText.textContent = playerScore;
    computerScoreText.textContent = computerScore;
    drawScoreText.textContent = drawScore;

}


// Start a new round
function restartGame() {

    if (!game) return;

    game.reset();

    gameFinished = false;

    game.setDifficulty(Number(difficultySelect.value));

    statusText.textContent = "Your Turn (X)";

    updateBoard();

}


// Change difficulty
difficultySelect.addEventListener("change", () => {

    if (!game) return;

    game.setDifficulty(Number(difficultySelect.value));

    restartGame();

});


// Connect board buttons to the game
cells.forEach((cell, index) => {

    cell.addEventListener("click", () => {

        handlePlayerMove(index);

    });

});


// Restart button
restartButton.addEventListener("click", restartGame);
