#include "modes.h"
#include "struct_handler.h"
#include "score.h"
#include <stdlib.h>

int main(int argc, char* argv[])
{
    dictionary_t dictionary;
    board_t board;

    //./wordlab check przyklady/dictionary.txt przyklady/A.txt 4 4 H DOM
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <mode> [additional arguments]\n", argv[0]);
        return 1;
    }
    if(load_dictionary(argv[2], &dictionary) == -1)
        {
            fprintf(stderr, "Error loading dictionary.\n");
            return 1;
        }
    if(load_board(argv[3], &board) == -1)
        {
            fprintf(stderr, "Error loading board.\n");
            return 1;
        }
    if(strcmp(argv[1], "check") == 0)
    {
        if (argc < 5) {
            fprintf(stderr, "Check mode usage: %s <mode> <dictionary_file> <board_file> <row> <col> <orientation> <word>\n", argv[0]);
            return 1;
        }
        if (strcmp(argv[4], "PASS") == 0) {
            if (argc != 5) {
                fprintf(stderr, "Check mode usage: %s <mode> <dictionary_file> <board_file> <row> <col> <orientation> <word>\n", argv[0]);
                return 1;
            }

            move_t best_move;
            int max_points;
            int result = solve(&dictionary, &board, &best_move, &max_points);
            if (result == ANSWER_PASS) {
                printf("VALID PASS\n");
            } else if (result == ANSWER_MOVE) {
                printf("INVALID\n");
            } else {
                return 1;
            }
            return 0;
        }
        if (argc != 8) {
        fprintf(stderr, "Check mode usage: %s <mode> <dictionary_file> <board_file> <row> <col> <orientation> <word>\n", argv[0]);
            return 1;
        }

        int row = atoi(argv[4]);
        int col = atoi(argv[5]);
        int orientation = -1;
        if (argv[6][0] == 'H' || argv[6][0] == 'h') {
            orientation = HORIZONTAL; // Horizontal
        } else if (argv[6][0] == 'V' || argv[6][0] == 'v') {
            orientation = VERTICAL; // Vertical
        } else {
            fprintf(stderr, "Invalid orientation. Use 'H' for horizontal or 'V' for vertical.\n");
            return 1;
        }
        char* word = argv[7];
        int points;
        int result = Check(&dictionary, &board, row, col, orientation, word, &points, SILENT);
        if (result == VALID)
        {
            printf("VALID %d\n", points);
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else if(strcmp(argv[1], "evaluate") == 0)
    {
        if (argc != 5) {
            fprintf(stderr, "Evaluate mode usage: %s <mode> <dictionary_file> <board_file> <answers_file>\n", argv[0]);
            return 1;
        }

        move_t best_move;
        int max_points;
        int solve_result = solve(&dictionary, &board, &best_move, &max_points);
        if (solve_result == ANSWER_MOVE) {
            printf("BEST %d %d %s %s %d\n",
                   best_move.row, best_move.col,
                   (best_move.orientation == HORIZONTAL) ? "H" : "V",
                   best_move.word, best_move.points);
        } else if (solve_result == ANSWER_PASS) {
            printf("BEST PASS\n");
        } else {
            return 1;
        }

        int status = evaluate(&dictionary, &board, argv[4],
                              solve_result == ANSWER_MOVE);
        if (status != 0) {
            fprintf(stderr, "Error reading answers file.\n");
            return 1;
        }
    }
    else if(strcmp(argv[1], "solve") == 0)
    {
        if (argc != 4) {
            fprintf(stderr, "Solve mode usage: %s <mode> <dictionary_file> <board_file>\n", argv[0]);
            return 1;
        }
        if(load_dictionary(argv[2], &dictionary) == -1)
        {
            fprintf(stderr, "Error loading dictionary.\n");
            return 1;
        }
        if(load_board(argv[3], &board) == -1)
        {
            fprintf(stderr, "Error loading board.\n");
            return 1;
        }
        move_t best_move;
        int max_points;
        int result = solve(&dictionary, &board, &best_move, &max_points);
        if (result == ANSWER_MOVE) {
            printf("%d %d %s %s %d\n",
                   best_move.row, best_move.col,
                   (best_move.orientation == HORIZONTAL) ? "H" : "V",
                   best_move.word, best_move.points);
        } else if (result == ANSWER_PASS) {
            printf("PASS\n");
        } else {
            return 1;
        }
    }
    else
    {
        fprintf(stderr, "Invalid mode selected.\n");
        return 1;
    }
    
    
    return 0;
}