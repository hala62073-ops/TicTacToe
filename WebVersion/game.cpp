#include <vector>
#include <string>
#include <random>
#include <algorithm>

#ifdef __EMSCRIPTEN__
#include <emscripten/bind.h>
using namespace emscripten;
#endif

using namespace std;


class TicTacToe
{
private:
    char board[3][3];
    int difficulty;
    char winner;

    bool isMovesLeft()
    {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (board[r][c] != 'X' && board[r][c] != 'O')
                    return true;

        return false;
    }

    char checkWinner()
    {
        for (int r = 0; r < 3; r++)
            if (board[r][0] == board[r][1] &&
                board[r][1] == board[r][2] &&
                (board[r][0] == 'X' || board[r][0] == 'O'))
                return board[r][0];

        for (int c = 0; c < 3; c++)
            if (board[0][c] == board[1][c] &&
                board[1][c] == board[2][c] &&
                (board[0][c] == 'X' || board[0][c] == 'O'))
                return board[0][c];

        if (board[0][0] == board[1][1] &&
            board[1][1] == board[2][2] &&
            (board[0][0] == 'X' || board[0][0] == 'O'))
            return board[0][0];

        if (board[0][2] == board[1][1] &&
            board[1][1] == board[2][0] &&
            (board[0][2] == 'X' || board[0][2] == 'O'))
            return board[0][2];

        if (!isMovesLeft())
            return 'D';

        return '\0';
    }

    int minimax(bool isMax, int depth)
    {
        char result = checkWinner();

        if (result == 'O') return 10 - depth;
        if (result == 'X') return depth - 10;
        if (result == 'D') return 0;

        if (isMax)
        {
            int best = -1000;

            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++)
                    if (board[r][c] != 'X' && board[r][c] != 'O')
                    {
                        char old = board[r][c];
                        board[r][c] = 'O';

                        best = max(best, minimax(false, depth + 1));

                        board[r][c] = old;
                    }

            return best;
        }
        else
        {
            int best = 1000;

            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++)
                    if (board[r][c] != 'X' && board[r][c] != 'O')
                    {
                        char old = board[r][c];
                        board[r][c] = 'X';

                        best = min(best, minimax(true, depth + 1));

                        board[r][c] = old;
                    }

            return best;
        }
    }

    void randomMove()
    {
        vector<int> emptyCells;

        for (int i = 0; i < 9; i++)
        {
            int r = i / 3;
            int c = i % 3;

            if (board[r][c] != 'X' && board[r][c] != 'O')
                emptyCells.push_back(i);
        }

        if (emptyCells.empty()) return;

        static random_device rd;
        static mt19937 gen(rd());

        uniform_int_distribution<int> dist(
            0, static_cast<int>(emptyCells.size()) - 1
        );

        int position = emptyCells[dist(gen)];

        board[position / 3][position % 3] = 'O';
    }

    void bestMove()
    {
        int bestScore = -1000;
        int bestPosition = -1;

        for (int i = 0; i < 9; i++)
        {
            int r = i / 3;
            int c = i % 3;

            if (board[r][c] != 'X' && board[r][c] != 'O')
            {
                char old = board[r][c];
                board[r][c] = 'O';

                int score = minimax(false, 0);

                board[r][c] = old;

                if (score > bestScore)
                {
                    bestScore = score;
                    bestPosition = i;
                }
            }
        }

        if (bestPosition != -1)
            board[bestPosition / 3][bestPosition % 3] = 'O';
    }

public:
    TicTacToe()
    {
        difficulty = 1;
        reset();
    }

    void reset()
    {
        char initial[3][3] = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                board[r][c] = initial[r][c];

        winner = '\0';
    }

    void setDifficulty(int level)
    {
        if (level == 1 || level == 2)
            difficulty = level;
    }

    bool playerMove(int position)
    {
        if (position < 0 || position > 8 || winner != '\0')
            return false;

        int r = position / 3;
        int c = position % 3;

        if (board[r][c] == 'X' || board[r][c] == 'O')
            return false;

        board[r][c] = 'X';
        winner = checkWinner();

        return true;
    }

    void computerMove()
    {
        if (winner != '\0') return;

        if (difficulty == 1)
            randomMove();
        else
            bestMove();

        winner = checkWinner();
    }

    string getBoard()
    {
        string result = "";

        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                result += board[r][c];

        return result;
    }

    string getWinner()
    {
        if (winner == 'X') return "X";
        if (winner == 'O') return "O";
        if (winner == 'D') return "Draw";

        return "";
    }

    bool isGameOver()
    {
        return winner != '\0';
    }
};

EMSCRIPTEN_BINDINGS(tictactoe_module)
{
    class_<TicTacToe>("TicTacToe")
        .constructor<>()
        .function("reset", &TicTacToe::reset)
        .function("setDifficulty", &TicTacToe::setDifficulty)
        .function("playerMove", &TicTacToe::playerMove)
        .function("computerMove", &TicTacToe::computerMove)
        .function("getBoard", &TicTacToe::getBoard)
        .function("getWinner", &TicTacToe::getWinner)
        .function("isGameOver", &TicTacToe::isGameOver);
}
