#include <stdio.h>
#include "struct_handler.h"
#include "modes.h"

int main(void)
{
    board_t board;
    dictionary_t dictionary;

    if (load_board("przyklady/A.txt", &board) != 0) {
        fprintf(stderr, "Blad wczytywania planszy\n");
        return 1;
    }
    if (load_dictionary("przyklady/dictionary.txt", &dictionary) != 0) {
        fprintf(stderr, "Blad wczytywania slownika\n");
        free_board(&board);
        return 1;
    }

    int status = evaluate(&dictionary, &board, "przyklady/answers.txt", 1);

    free_board(&board);
    free_dictionary(&dictionary);

    return status == 0 ? 0 : 1;
}