#ifndef MOVES_H
#define MOVES_H

int isValidMove(int r, int c, char player);
void makeMove(int r, int c, char player);
int hasValidMove(char player);
char opponent(char p);

#endif
