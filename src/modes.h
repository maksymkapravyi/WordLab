#ifndef MODES
#define MODES

#define VALID 0
#define INVALID 1
#define VALIDPASS 2

#include <string.h>
#include "reader.h"
int Check(dictionary_t* dictionary, board_t* board, int row, int col, char* orientation,const char* word, int* points);

#endif // !MODES