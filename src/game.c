#include <stdio.h>
#include "board.h"
#include "moves.h"
#include "game.h"

void countScore() {
    int b=0, w=0;

    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++) {
            if(board[i][j]=='B') b++;
            else if(board[i][j]=='W') w++;
        }

    printf("\nScore -> B: %d | W: %d\n", b, w);

    if(b>w) printf("Black wins!\n");
    else if(w>b) printf("White wins!\n");
    else printf("Draw!\n");
}

void gameLoop() {
    char current = 'B';

    while(1) {
        printBoard();

        if(!hasValidMove('B') && !hasValidMove('W')) {
            printf("\nNo more moves available!\n");
            break;
        }

        if(!hasValidMove(current)) {
            printf("Player %c has no moves. Skipping turn.\n", current);
            current = opponent(current);
            continue;
        }

        int r, c;
        printf("Player %c enter row and col: ", current);
        scanf("%d %d", &r, &c);

        if(isValidMove(r,c,current)) {
            makeMove(r,c,current);
            current = opponent(current);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printBoard();
    countScore();
}
