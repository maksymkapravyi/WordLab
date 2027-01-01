CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -I. -Isrc

SRC = src/modes.c src/struct_handler.c src/score.c

all: wordlab

wordlab: src/main.c $(SRC)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o wordlab

game: src/game.c $(SRC)
	$(CC) $(CFLAGS) src/game.c $(SRC) -o game

test_evaluate: test/test_evaluate.c $(SRC)
	$(CC) $(CFLAGS) test/test_evaluate.c $(SRC) -o test_evaluate

test_read: test/test_read.c $(SRC)
	$(CC) $(CFLAGS) test/test_read.c $(SRC) -o test_read

test_score: test/test_score.c $(SRC)
	$(CC) $(CFLAGS) test/test_score.c $(SRC) -o test_score

test: test_evaluate test_read test_score
	./test_evaluate
	./test_read
	./test_score

test_edge: wordlab
	./wordlab check przyklady/dictionary.txt test/edge.txt 3 3 H DOM
	./wordlab check przyklady/dictionary.txt test/edge.txt 3 4 H DOM
	./wordlab check przyklady/dictionary.txt test/edge.txt 2 3 H DOM

clean:
	rm -f wordlab game test_evaluate test_read test_score

.PHONY: all test clean