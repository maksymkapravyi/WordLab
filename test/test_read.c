#include <stdio.h>
#include <string.h>
#include "struct_handler.h"

int main(void){
    board_t board;
    dictionary_t dictionary;

    if (load_board("przyklady/A.txt", &board) != 0) {
        fprintf(stderr, "Plansza nie wczytana\n");
        return 1;
    }
    if (load_dictionary("przyklady/dictionary.txt", &dictionary) != 0) {
        fprintf(stderr, "Slownik nie wczytany\n");
        free_board(&board);
        return 1;
    }

    printf("Plansza %d x %d:\n", board.row_count, board.col_count);
    for (int row = 0; row < board.row_count; row++) {
        printf("%s\n", board.cells[row]);
    }
    printf("Litery: %s\n", board.available_letters);
    printf("Slowa:\n");
    for (int i = 0; i < dictionary.word_count; i++){
        printf("%s\n", dictionary.words[i]);
    }

    free_board(&board);
    free_dictionary(&dictionary);

    return 0;
}