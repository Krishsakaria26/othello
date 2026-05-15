CC = gcc
CFLAGS = -Iinclude

SRC = src/main.c src/board.c src/moves.c src/game.c src/gui.c
OUT = othello
LIBS = -luser32 -lgdi32

all:
	$(CC) $(SRC) -o $(OUT) $(CFLAGS) $(LIBS)

clean:
	rm -f $(OUT)