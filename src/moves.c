#include "board.h"
#include "moves.h"

int dirs[8][2] = {
    {-1,-1}, {-1,0}, {-1,1},
    {0,-1},          {0,1},
    {1,-1},  {1,0},  {1,1}
};

int inBounds(int r, int c) {
    return r>=0 && r<SIZE && c>=0 && c<SIZE;
}

char opponent(char p) {
    return (p=='B') ? 'W' : 'B';
}

int isValidMove(int r, int c, char player) {
    if(!inBounds(r,c) || board[r][c] != '.') return 0;

    char opp = opponent(player);

    for(int d=0; d<8; d++) {
        int i = r + dirs[d][0];
        int j = c + dirs[d][1];
        int foundOpp = 0;

        while(inBounds(i,j) && board[i][j] == opp) {
            i += dirs[d][0];
            j += dirs[d][1];
            foundOpp = 1;
        }

        if(foundOpp && inBounds(i,j) && board[i][j] == player)
            return 1;
    }

    return 0;
}

void makeMove(int r, int c, char player) {
    char opp = opponent(player);
    board[r][c] = player;

    for(int d=0; d<8; d++) {
        int i = r + dirs[d][0];
        int j = c + dirs[d][1];

        int path[SIZE][2];
        int count = 0;

        while(inBounds(i,j) && board[i][j] == opp) {
            path[count][0] = i;
            path[count][1] = j;
            count++;

            i += dirs[d][0];
            j += dirs[d][1];
        }

        if(count > 0 && inBounds(i,j) && board[i][j] == player) {
            for(int k=0;k<count;k++) {
                board[path[k][0]][path[k][1]] = player;
            }
        }
    }
}

int hasValidMove(char player) {
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            if(isValidMove(i,j,player))
                return 1;
    return 0;
}
