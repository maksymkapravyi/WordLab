all:
	gcc -std=c17 -Wall -Wextra -Wpedantic -I. -Isrc src/main.c src/modes.c src/reader.c src/score.c -o wordlab

clean:
	rm -f wordlab