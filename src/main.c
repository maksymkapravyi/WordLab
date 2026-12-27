#include "modes.h"
#include "reader.h"
#include "score.h"
#include <stdio.h>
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
        char orientation = argv[6][0];
        char* word = argv[7];
        int points;
        Check(&dictionary, &board, row, col, &orientation, word, &points);
    }
    else
    {
        printf("Invalid mode selected.\n");
        return 1;
    }
    
    
    return 0;
}