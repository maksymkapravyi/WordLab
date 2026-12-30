#include "modes.h"
#include "struct_handler.h"
#include "score.h"
#include <stdlib.h>

int main(int argc, char* argv[])
{
    dictionary_t dictionary;
    board_t board;

    //./wordlab check przyklady/dictionary.txt przyklady/A.txt 4 4 H DOM
    if (argc < 2) 
    {
        printf("Usage: %s <mode> <dictionary_file> <board_file> <row> <col> <orientation> <word>\n", argv[0]);
        return 1;
    }
    if(strcmp(argv[1], "check") == 0)
    {
        if (argc != 8) {
        printf("Check mode usage: %s <mode> <dictionary_file> <board_file> <row> <col> <orientation> <word>\n", argv[0]);
        return 1;
        }
        if(load_dictionary(argv[2], &dictionary) == -1)
        {
            printf("Error loading dictionary.\n");
            return 1;
        }
        if(load_board(argv[3], &board) == -1)
        {
            printf("Error loading board.\n");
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
            printf("Invalid orientation. Use 'H' for horizontal or 'V' for vertical.\n");
            return 1;
        }
        char* word = argv[7];
        int points;
        int result = Check(&dictionary, &board, row, col, orientation, word, &points, PRINT_LOG);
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
            printf("Evaluate mode usage: %s <mode> <dictionary_file> <board_file> <answers_file>\n", argv[0]);
            return 1;
        }
        if(load_dictionary(argv[2], &dictionary) == -1)
        {
            printf("Error loading dictionary.\n");
            return 1;
        }
        if(load_board(argv[3], &board) == -1)
        {
            printf("Error loading board.\n");
            return 1;
        }
        int has_move = atoi(argv[4]);
        evaluate(&dictionary, &board, argv[4], has_move);
    }
    else if(strcmp(argv[1], "solve") == 0)
    {
        if (argc != 4) {
            printf("Solve mode usage: %s <mode> <dictionary_file> <board_file>\n", argv[0]);
            return 1;
        }
        if(load_dictionary(argv[2], &dictionary) == -1)
        {
            printf("Error loading dictionary.\n");
            return 1;
        }
        if(load_board(argv[3], &board) == -1)
        {
            printf("Error loading board.\n");
            return 1;
        }
        move_t best_move;
        int max_points;
        int result = solve(&dictionary, &board, &best_move, &max_points);
        if (result == ANSWER_MOVE) {
            printf("Best move: Row: %d, Col: %d, Orientation: %s, Word: %s, Points: %d\n",
                   best_move.row, best_move.col,
                   (best_move.orientation == HORIZONTAL) ? "H" : "V",
                   best_move.word, best_move.points);
        } else if (result == ANSWER_PASS) {
            printf("No valid moves found.\n");
        }
    }
    else
    {
        printf("Invalid mode selected.\n");
        return 1;
    }
    
    
    return 0;
}