#include <iostream>
#include "SUS.h"
using namespace std;

void printBoard(char board[3][3])
{
    cout << "\n";
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j] << " ";
        }
        cout << "\n";
    }
}

bool isSUS(char a, char b, char c)
{
    return a == 'S' && b == 'U' && c == 'S';
}

void playSUS()
{
    char board[3][3];
    int score1 = 0, score2 = 0;
    char letter1, letter2;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = '-';

    cout << "Player 1, choose your letter (S or U): ";
    cin >> letter1;

    while (letter1 != 'S' && letter1 != 's' &&
           letter1 != 'U' && letter1 != 'u')
    {
        cout << "Please enter S or U: ";
        cin >> letter1;
    }

    if (letter1 == 's') letter1 = 'S';
    if (letter1 == 'u') letter1 = 'U';

    if (letter1 == 'S') letter2 = 'U';
    else letter2 = 'S';

    int move = 0;

    while (move < 9)
    {
        printBoard(board);

        int row, col;
        char currentLetter;

        if (move % 2 == 0)
        {
            cout << "Player 1 (" << letter1 << "), enter row and column (1-3): ";
            currentLetter = letter1;
        }
        else
        {
            cout << "Player 2 (" << letter2 << "), enter row and column (1-3): ";
            currentLetter = letter2;
        }

        cin >> row >> col;

        while (row < 1 || row > 3 || col < 1 || col > 3 ||
               board[row - 1][col - 1] != '-')
        {
            cout << "Invalid place. Enter an empty row and column (1-3): ";
            cin >> row >> col;
        }

        row--;
        col--;
        board[row][col] = currentLetter;

        int points = 0;

        if (isSUS(board[row][0], board[row][1], board[row][2]))
            points++;

        if (isSUS(board[0][col], board[1][col], board[2][col]))
            points++;

        if (row == col && isSUS(board[0][0], board[1][1], board[2][2]))
            points++;

        if (row + col == 2 && isSUS(board[0][2], board[1][1], board[2][0]))
