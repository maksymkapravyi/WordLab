#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "struct_handler.h"
#include "modes.h"

#define BOARD_SIZE 5
#define SAVE_FILE "partia.txt"

int main(void)
{
    dictionary_t dictionary;
    board_t board;

    if (load_dictionary("przyklady/dictionary.txt", &dictionary) != 0) {
        fprintf(stderr, "Blad wczytywania slownika\n");
        return 1;
    }
    char letters[2][MAX_AVAILABLE_LETTERS + 1] = {"DOMKOT", "TOMKOT"};
    int scores[2] = {0, 0};

    game_t game;
    game.row_count = BOARD_SIZE;
    game.col_count = BOARD_SIZE;
    game.move_count = 0;

    char answer = 'n';
    printf("Wczytac zapisana partie? (t/n): ");
    if (scanf(" %c", &answer) != 1) {
        answer = 'n';
    }

    if (answer == 't' && load_game(&game, SAVE_FILE) != 0) {
        fprintf(stderr, "Blad wczytywania partii\n");
        free_dictionary(&dictionary);
        return 1;
    }

    if (create_empty_board(&board, game.row_count, game.col_count) != 0) {
        fprintf(stderr, "Blad alokacji pamieci\n");
        free_dictionary(&dictionary);
        return 1;
    }

    if (answer == 't') {
        restore_state(&game, &board, scores, letters);
    } else {
        store_state(&game, &board, scores, letters);
    }

    while (1) {
        int player = game.move_count % 2;

        print_board(&board);
        printf("Gracz %d, litery: %s, punkty: %d\n",
               player + 1, letters[player], scores[player]);
        printf("Ruch (wiersz kolumna H/V slowo), \nback = cofniecie o jeden ruch, \nquit = koniec, \nsave = zapisanie partii: \n");
        printf("pass = pasowanie, \nend = skonczenie partii\n");

        move_t move;
        char direction;
        char word[MAX_WORD_LENGTH + 1];
        char command[MAX_WORD_LENGTH + 1];

        if (scanf("%31s", command) != 1) {
            printf("Nie udalo sie wczytac komendy\n");
            break;
        }

        if(strcmp(command, "quit") == 0) {
            break;
        }

        if (strcmp(command, "back") == 0) {
            if (game.move_count == 0) {
                printf("Nie ma czego cofac\n");
                continue;
            }
            game.move_count--;
            restore_state(&game, &board, scores, letters);
            continue;
        }

        if (strcmp(command, "save") == 0) {
            if (save_game(&game, SAVE_FILE) != 0) {
                fprintf(stderr, "Nie udalo sie zapisac partii\n");
            } else {
                printf("Zapisano partie\n");
            }
            continue;
        }

        if (strcmp(command, "pass") == 0) {
            game.move_count++;
            store_state(&game, &board, scores, letters);
            continue;
        }

        if (strcmp(command, "end") == 0) {
            printf("Gracz 1: %d, gracz 2: %d\n", scores[0], scores[1]);

            if (scores[0] > scores[1]) {
                printf("Wygral gracz 1!\n");
            } else if (scores[1] > scores[0]) {
                printf("Wygral gracz 2!\n");
            } else {
                printf("Remis\n");
            }
            break;
        }

        if (game.move_count >= MAX_AVAILABLE_LETTERS * 2) {
                printf("Historia pelna, wpisz end i/lub save\n");
                clear_line();
                continue;
            }

        move.row = atoi(command);
        if (scanf("%d %c %31s", &move.col, &direction, word) != 3) {
            clear_line();
            break;
        }

        if (direction != 'H' && direction != 'V') {
            printf("Kierunek to H albo V\n");
            clear_line();
            continue;
        }
        move.orientation = (direction == 'H') ? HORIZONTAL : VERTICAL;
        move.word = word;

        strcpy(board.available_letters, letters[player]);
        
        if (Check(&dictionary, &board, move.row, move.col, move.orientation,
                  move.word, &move.points, PRINT_LOG) == VALID) {
            make_move(&board, &move, letters[player]);
            scores[player] += move.points;
            printf("+%d punktow\n", move.points);

            game.move_count++;
            store_state(&game, &board, scores, letters);
        } else {
            printf("Sprobuj jeszcze raz\n");
        }
        clear_line();
    }

    free_board(&board);
    free_dictionary(&dictionary);
    return 0;
}