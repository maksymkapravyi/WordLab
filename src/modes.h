#ifndef MODES
#define MODES

#define VALID 0
#define INVALID 1
#define VALIDPASS 2

#define HORIZONTAL 0
#define VERTICAL 1

#define PRINT_LOG 1
#define SILENT 0

#include <string.h>
#include "struct_handler.h"
#include <stdio.h>

int Check(dictionary_t* dictionary, const board_t* board, int row, int col, int orientation,const char* word, int* points, int log_mode); //zwraca VALID lub INVALID, jeżeli inne niż VALID to points = -1

int evaluate(dictionary_t *dictionary, board_t *board, const char *answers_path, int has_move);


int solve(dictionary_t *dictionary, board_t *board, move_t *best_m, int *max_p);

#endif // !MODES