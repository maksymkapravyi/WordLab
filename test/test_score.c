#include <stdio.h>
#include "struct_handler.h"
#include "score.h"

int main(void)
{
    board_t board;

    if (load_board("przyklady/A.txt", &board) != 0) {
        fprintf(stderr, "Blad wczytywania planszy\n");
        return 1;
    }

    for (int row = 0; row < board.row_count; row++) {
        printf("%s\n", board.cells[row]);
    }

    int points = score(board, "DOM", 'H', 4, 4);

    printf("\nDOM: %d\n", points);

    free_board(&board);
    return 0;
}