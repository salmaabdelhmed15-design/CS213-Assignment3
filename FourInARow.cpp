#include <iostream>
#include "FourInARow.h"
using namespace std;

void printBoard(char board[6][7])
{
    cout << "\n";
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 7; j++)
            cout << board[i][j] << " ";
        cout << "\n";
    }

    cout << "1 2 3 4 5 6 7\n";
}

int countDirection(char board[6][7], int row, int col,
                   int rowStep, int colStep, char symbol)
{
    int count = 0;
    row += rowStep;
    col += colStep;

    while (row >= 0 && row < 6 && col >= 0 && col < 7 &&
           board[row][col] == symbol)
    {
        count++;
        row += rowStep;
        col += colStep;
    }

    return count;
}

bool checkWin(char board[6][7], int row, int col, char symbol)
{
    int count;

    count = 1 + countDirection(board, row, col, 0, 1, symbol)
              + countDirection(board, row, col, 0, -1, symbol);
    if (count >= 4) return true;

    count = 1 + countDirection(board, row, col, 1, 0, symbol)
              + countDirection(board, row, col, -1, 0, symbol);
    if (count >= 4) return true;

    count = 1 + countDirection(board, row, col, 1, 1, symbol)
              + countDirection(board, row, col, -1, -1, symbol);
    if (count >= 4) return true;

    count = 1 + countDirection(board, row, col, 1, -1, symbol)
              + countDirection(board, row, col, -1, 1, symbol);
    if (count >= 4) return true;

    return false;
}

void playFourInARow()
{
    char board[6][7];

    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 7; j++)
            board[i][j] = '-';

    int moves = 0;

    while (moves < 42)
    {
        printBoard(board);

        char symbol;
        if (moves % 2 == 0)
            symbol = 'X';
        else
            symbol = 'O';

        int col;
        cout << "Player " << symbol << ", choose a column (1-7): ";
        cin >> col;

        while (col < 1 || col > 7 || board[0][col - 1] != '-')
        {
            cout << "Invalid or full column. Choose another column (1-7): ";
            cin >> col;
        }

        col--;

        int row = 5;
        while (board[row][col] != '-')
            row--;

        board[row][col] = symbol;
        moves++;

        if (checkWin(board, row, col, symbol))
        {
            printBoard(board);
            cout << "Player " << symbol << " wins!\n";
            return;
        }
    }

    printBoard(board);
    cout << "The game is a draw!\n";
}
