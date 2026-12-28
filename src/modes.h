#ifndef MODES
#define MODES

#define VALID 0
#define INVALID 1
#define VALIDPASS 2

#define HORIZONTAL 0
#define VERTICAL 1

#include <string.h>
#include "reader.h"
#include <stdio.h>

int Check(dictionary_t* dictionary, board_t* board, int row, int col, int orientation,const char* word, int* points);

int evaluate(dictionary_t *dictionary, board_t *board, const char *answers_path, int has_move);

#endif // !MODES