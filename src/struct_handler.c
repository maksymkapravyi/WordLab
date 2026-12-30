#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "struct_handler.h"

#define TO_TEXT(value) #value
#define NUMBER_TO_TEXT(value) TO_TEXT(value)

#define BOARD_ROW_FORMAT "%" NUMBER_TO_TEXT(MAX_BOARD_SIZE) "s"
#define LETTERS_FORMAT   "%" NUMBER_TO_TEXT(MAX_AVAILABLE_LETTERS) "s"
#define WORD_FORMAT      "%" NUMBER_TO_TEXT(MAX_WORD_LENGTH) "s"

int load_board(const char *path, board_t *board)
{
    board->row_count = 0;
    board->col_count = 0;
    board->cells = NULL;
    board->available_letters[0] = '\0';

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return -1;
    }

    if (fscanf(file, "%d %d", &board->row_count, &board->col_count) != 2) {
        goto error;
    }
    if (board->row_count < 1 || board->row_count > MAX_BOARD_SIZE ||
        board->col_count < 1 || board->col_count > MAX_BOARD_SIZE) {
        board->row_count = 0;
        goto error;
    }

    board->cells = calloc(board->row_count, sizeof(char *));
    if (board->cells == NULL) {
        goto error;
    }

    for (int row = 0; row < board->row_count; row++) {
        board->cells[row] = malloc(board->col_count + 1);
        if (board->cells[row] == NULL) {
            goto error;
        }

        char line[MAX_BOARD_SIZE + 1];
        if (fscanf(file, BOARD_ROW_FORMAT, line) != 1 ||
            (int)strlen(line) != board->col_count) {
            goto error;
        }
        strcpy(board->cells[row], line);
    }

    if (fscanf(file, LETTERS_FORMAT, board->available_letters) != 1) {
        goto error;
    }

    if (strcmp(board->available_letters, "-") == 0) {
        board->available_letters[0] = '\0';
    }

    fclose(file);
    return 0;

error:
    fclose(file);
    free_board(board);
    return -1;
}

int is_board_empty(const board_t *board)
{
    for (int r = 0; r < board->row_count; r++) {
        for (int c = 0; c < board->col_count; c++) {
            if (board->cells[r][c] != '.') {
                return 0;
            }
        }
    }
    return 1;
}

int create_empty_board(board_t *board, int rows, int cols)
{
    board->row_count = rows;
    board->col_count = cols;
    board->available_letters[0] = '\0';

    board->cells = calloc(rows, sizeof(char *));
    if (board->cells == NULL) {
        return -1;
    }

    for (int r = 0; r < rows; r++) {
        board->cells[r] = malloc(cols + 1);
        if (board->cells[r] == NULL) {
            free_board(board);
            return -1;
        }
        memset(board->cells[r], '.', cols);
        board->cells[r][cols] = '\0';
    }
    return 0;
}

void print_board(const board_t *board)
{
    for (int r = 0; r < board->row_count; r++) {
        printf("%s\n", board->cells[r]);
    }
}

void make_move(board_t *board, const move_t *move, char *letters)
{
    for (int i = 0; move->word[i] != '\0'; i++) {
        int row = move->row - 1;
        int column = move->col - 1;

        if (move->orientation == HORIZONTAL) {
            column += i;
        } else {
            row += i;
        }

        if (board->cells[row][column] == '.') {
            board->cells[row][column] = move->word[i];
            remove_letter(letters, move->word[i]);
        }
    }
}

void remove_letter(char *letters, char letter)
{
    int length = strlen(letters);
    int position = -1;

    for (int i = 0; i < length; i++) {
        if (letters[i] == letter) {
            position = i;
            break; 
        }
    }

    if (position == -1) {
        return;
    }

    for (int i = position; i < length; i++) {
        letters[i] = letters[i + 1];
    }
}

void store_state(game_t *game, const board_t *board, const int scores[2],
                 char letters[2][MAX_AVAILABLE_LETTERS + 1])
{
    game_state_t *state = &game->states[game->move_count];

    for (int r = 0; r < game->row_count; r++) {
        strcpy(state->cells[r], board->cells[r]);
    }
    for (int p = 0; p < 2; p++) {
        state->scores[p] = scores[p];
        strcpy(state->letters[p], letters[p]);
    }
}

void restore_state(const game_t *game, board_t *board, int scores[2],
                   char letters[2][MAX_AVAILABLE_LETTERS + 1])
{
    const game_state_t *state = &game->states[game->move_count];

    for (int r = 0; r < game->row_count; r++) {
        strcpy(board->cells[r], state->cells[r]);
    }
    for (int p = 0; p < 2; p++) {
        scores[p] = state->scores[p];
        strcpy(letters[p], state->letters[p]);
    }
}

int save_game(const game_t *game, const char *path)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    fprintf(file, "%d %d\n", game->row_count, game->col_count);
    fprintf(file, "%d\n", game->move_count);

    for (int s = 0; s <= game->move_count; s++) {
        const game_state_t *state = &game->states[s];

        for (int r = 0; r < game->row_count; r++) {
            fprintf(file, "%s\n", state->cells[r]);
        }
        fprintf(file, "%d %d\n", state->scores[0], state->scores[1]);
        for (int p = 0; p < 2; p++) {
            if (state->letters[p][0] == '\0') {
                fprintf(file, "- ");
            } else {
                fprintf(file, "%s ", state->letters[p]);
            }
        }
    }

    if (fclose(file) != 0) {
        return -1;
    }
    return 0;
}

int load_state(FILE *file, const game_t *game, game_state_t *state)
{
    for (int r = 0; r < game->row_count; r++) {
        if (fscanf(file, "%31s", state->cells[r]) != 1 ||
            (int)strlen(state->cells[r]) != game->col_count) {
            return -1;
        }
    }

    if (fscanf(file, "%d %d", &state->scores[0], &state->scores[1]) != 2 ||
        fscanf(file, "%15s %15s", state->letters[0], state->letters[1]) != 2) {
        return -1;
    }

    for (int p = 0; p < 2; p++) {
        if (strcmp(state->letters[p], "-") == 0) {
            state->letters[p][0] = '\0';
        }
    }
    return 0;
}

int load_game(game_t *game, const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return -1;
    }

    int status = 0;

    if (fscanf(file, "%d %d %d", &game->row_count, &game->col_count,
               &game->move_count) != 3 ||
        game->row_count < 1 || game->row_count > MAX_BOARD_SIZE ||
        game->col_count < 1 || game->col_count > MAX_BOARD_SIZE ||
        game->move_count < 0 || game->move_count >= MAX_AVAILABLE_LETTERS * 2 +1) {
        status = -1;
    }

    for (int s = 0; status == 0 && s <= game->move_count; s++) {
        status = load_state(file, game, &game->states[s]);
    }

    fclose(file);
    return status;
}

void clear_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int load_dictionary(const char *path, dictionary_t *dictionary)
{
    dictionary->words = NULL;
    dictionary->word_count = 0;

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return -1;
    }

    int capacity = 0;
    char word[MAX_WORD_LENGTH + 1];

        while (fscanf(file, WORD_FORMAT, word) == 1) {
        if (dictionary->word_count == capacity) {
            capacity = (capacity == 0) ? 64 : capacity * 2;
            char **bigger = realloc(dictionary->words,
                                    capacity * sizeof(char *));
            if (bigger == NULL) {
                goto error;
            }
            dictionary->words = bigger;
        }

        char *copy = malloc(strlen(word) + 1);
        if (copy == NULL) {
            goto error;
        }
        strcpy(copy, word);
        dictionary->words[dictionary->word_count++] = copy;
    }

    if (ferror(file)) {
        goto error;
    }

    fclose(file);
    return 0;

error:
    fclose(file);
    free_dictionary(dictionary);
    return -1;
}

int lookup_word(const char *word, const dictionary_t *dictionary)
{
    for (int index = 0; index < dictionary->word_count; index++) {
        if (strcmp(word, dictionary->words[index]) == 0) {
            return 0;
        }
    }
    return -1;
}

void free_board(board_t *board)
{
    if (board->cells != NULL) {
        for (int row = 0; row < board->row_count; row++) {
            free(board->cells[row]);
        }
        free(board->cells);
        board->cells = NULL;
    }
}

void free_dictionary(dictionary_t *dictionary)
{
    for (int index = 0; index < dictionary->word_count; index++) {
        free(dictionary->words[index]);
    }
    free(dictionary->words);
    dictionary->words = NULL;
    dictionary->word_count = 0;
}

int read_answer(FILE *file, answer_t *answer)
{
    char token[33];

    int result = fscanf(file, "%32s", answer->id);
    if (result == EOF) {
        return ferror(file) ? -1 : 0;
    }
    if (result != 1 || fscanf(file, "%32s", token) != 1) {
        return -1;
    }

    if (strcmp(token, "PASS") == 0) {
        answer->type = ANSWER_PASS;
        return 1;
    }
    if (strcmp(token, "FORMAT_ERROR") == 0) {
        answer->type = ANSWER_FORMAT_ERROR;
        return 1;
    }

    answer->type = ANSWER_MOVE;
    answer->row = atoi(token);
    if (fscanf(file, "%d %c %31s %d", &answer->col, &answer->direction,
               answer->word, &answer->declared_points) != 4) {
        return -1;
    }
    return 1;
}