#ifndef READER_H
#define READER_H

#include <stdio.h>

#define MAX_WORD_LENGTH 127
#define MAX_BOARD_SIZE 127
#define MAX_AVAILABLE_LETTERS 127

typedef struct {
    int row_count;
    int col_count;
    char **cells;
    char available_letters[MAX_AVAILABLE_LETTERS + 1]; 
} board_t;

typedef struct {
    char **words;
    int word_count;
} dictionary_t;

typedef enum { ANSWER_MOVE, ANSWER_PASS, ANSWER_FORMAT_ERROR } answer_type_t;

typedef struct {
    char id[33];
    answer_type_t type;
    int row, col;
    char direction;
    char word[32];
    int declared_points;
} answer_t;

typedef struct{
    int row;
    int col;
    int orientation;
    char* word;
    int points;
} move_t;

int read_answer(FILE *file, answer_t *answer);

int load_board(const char *path, board_t *board);
int load_dictionary(const char *path, dictionary_t *dictionary);
int is_board_empty(const board_t *board);

void free_board(board_t *board);
void free_dictionary(dictionary_t *dictionary);
int lookup_word(const char *word, const dictionary_t *dictionary);

#endif