CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -I. -Isrc

SRC = src/modes.c src/reader.c src/score.c

all: wordlab

wordlab: src/main.c $(SRC)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o wordlab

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

clean:
	rm -f wordlab test_evaluate test_read test_score

.PHONY: all test clean