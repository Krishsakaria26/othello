#include <stdio.h>
#include "board.h"

char board[SIZE][SIZE];

void initBoard() {
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            board[i][j] = '.';

    board[3][3] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
    board[4][4] = 'W';
}

void printBoard() {
    printf("\n  ");
    for(int i=0;i<SIZE;i++) printf("%d ", i);
    printf("\n");

    for(int i=0;i<SIZE;i++) {
        printf("%d ", i);
        for(int j=0;j<SIZE;j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}
