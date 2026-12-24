#ifndef READER_H
#define READER_H

#define MAX_WORD_LENGTH 127
#define MAX_BOARD_SIZE 127
#define MAX_AVAILABLE_LETTERS 127

typedef struct {
    int row_count;
    int col_count;
    char **cells;
    char available_letters[MAX_AVAILABLE_LETTERS + 1]; /* "" gdy brak */
} board_t;

typedef struct {
    char **words;
    int word_count;
} dictionary_t;

/* Zwracaja 0, gdy sie udalo, i -1 przy bledzie. */
int load_board(const char *path, board_t *board);
int load_dictionary(const char *path, dictionary_t *dictionary);

void free_board(board_t *board);
void free_dictionary(dictionary_t *dictionary);

#endif