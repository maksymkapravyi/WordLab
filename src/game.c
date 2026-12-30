#include <stdio.h>
#include <string.h>
#include "struct_handler.h"
#include "modes.h"

#define BOARD_SIZE 5

int main(void)
{
    dictionary_t dictionary;
    board_t board;

    if (load_dictionary("przyklady/dictionary.txt", &dictionary) != 0) {
        fprintf(stderr, "Blad wczytywania slownika\n");
        return 1;
    }
    if (create_empty_board(&board, BOARD_SIZE, BOARD_SIZE) != 0) {
        fprintf(stderr, "Blad alokacji pamieci\n");
        free_dictionary(&dictionary);
        return 1;
    }

    char letters[2][MAX_AVAILABLE_LETTERS + 1] = {"DOMKOT", "TOMKOT"};
    int scores[2] = {0, 0};
    int player = 0;

    while (1) {
        print_board(&board);
        printf("Gracz %d, litery: %s, punkty: %d\n",
               player + 1, letters[player], scores[player]);
        printf("Ruch (wiersz kolumna H/V slowo), q = koniec: ");

        move_t move;
        char direction;
        char word[MAX_WORD_LENGTH + 1];

        if (scanf("%d %d %c %31s", &move.row, &move.col,
                  &direction, word) != 4) {
            break;
        }

        if (direction != 'H' && direction != 'V') {
            printf("Kierunek to H albo V\n");
            continue;
        }
        move.orientation = (direction == 'H') ? HORIZONTAL : VERTICAL;
        move.word = word;

        strcpy(board.available_letters, letters[player]);
        
        if (Check(&dictionary, &board, move.row, move.col, move.orientation,
                  move.word, &move.points, PRINT_LOG) == VALID) {
            make_move(&board, &move, letters[player]);
            scores[player] += move.points;
            printf("+%d punktow\n", move.points);
            player = 1 - player; 
        } else {
            printf("Sprobuj jeszcze raz\n");
        }
    }

    free_board(&board);
    free_dictionary(&dictionary);
    return 0;
}