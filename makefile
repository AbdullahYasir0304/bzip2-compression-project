CC = gcc
CFLAGS = -Iinclude

SRC = src/main.c src/block.c src/rle.c src/bwt.c
OUT = app

all:
	$(CC) $(SRC) $(CFLAGS) -o $(OUT)

run:
	./app

clean:
	rm -f $(OUT)