#ifndef READER_H
#define READER_H

#include <stdio.h>

#define MAX_WORD_LENGTH 127
#define MAX_BOARD_SIZE 127
#define MAX_AVAILABLE_LETTERS 127

#define HORIZONTAL 0
#define VERTICAL 1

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

typedef struct {
    char cells[MAX_BOARD_SIZE][MAX_BOARD_SIZE + 1];
    int scores[2];
    char letters[2][MAX_AVAILABLE_LETTERS + 1];
} game_state_t;

typedef struct {
    int row_count;
    int col_count;
    int move_count;
    game_state_t states[MAX_AVAILABLE_LETTERS * 2 + 1]; 
} game_t;

int read_answer(FILE *file, answer_t *answer);

void remove_letter(char *letters, char letter);

int load_board(const char *path, board_t *board);
int load_dictionary(const char *path, dictionary_t *dictionary);
int is_board_empty(const board_t *board);
int create_empty_board(board_t *board, int rows, int cols);

void print_board(const board_t *board);
void make_move(board_t *board, const move_t *move, char *letters);
void store_state(game_t *game, const board_t *board, const int scores[2], char letters[2][MAX_AVAILABLE_LETTERS + 1]);
void restore_state(const game_t *game, board_t *board, int scores[2], char letters[2][MAX_AVAILABLE_LETTERS + 1]);
int save_game(const game_t *game, const char *path);
int load_game(game_t *game, const char *path);
void clear_line(void);


void free_board(board_t *board);
void free_dictionary(dictionary_t *dictionary);
int lookup_word(const char *word, const dictionary_t *dictionary);

#endif