#include <stdio.h>
#include "score.h"

int main(void)
{
    char row1[] = ".......";
    char row2[] = ".......";
    char row3[] = "..KOT..";
    char row4[] = "....O..";
    char row5[] = "....M..";
    char row6[] = ".......";
    char row7[] = ".......";

    char *rows[] = {row1, row2, row3, row4, row5, row6, row7};
    char **board = rows;

    int points = score(board, 7, 7, "EK", 'V', 5, 6);

    printf("tomEK: %d punktow\n", points);
    return 0;
}