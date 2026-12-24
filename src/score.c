#include "score.h"
#include "points.h"

//suma liter dodatkowych slow
//jezeli row_step = 1 to idzie w prawo, jezeli col_step = -1 to idzie do gory itd
static int sum_side(char **board, int board_rows, int board_cols,
                    int row, int col, int row_step, int col_step)
{
    int sum = 0;

    row += row_step;
    col += col_step;

    while (row >= 0 && row < board_rows && col >= 0 && col < board_cols
           && board[row][col] != '.') {
        sum += LETTER_POINTS[board[row][col] - 'A'];
        row += row_step;
        col += col_step;
    }

    return sum;
}

int score(char **board, int board_rows, int board_cols, const char *word,
          char direction, int start_col, int start_row)
{
    int total = 0;
    start_row -= 1;
    start_col -= 1;

    int row_step = (direction == 'V');
    int col_step = (direction == 'H');

    for (int i = 0; word[i] != '\0'; i++) {

        //przechodzimy na i-ty element slowa
        int row = start_row + i * row_step;
        int col = start_col + i * col_step;
        total += LETTER_POINTS[word[i] - 'A'];

        //idziemy w boki od tego slowa i doliczamy te punkty
        if (board[row][col] == '.') {
            total += sum_side(board, board_rows, board_cols,
                                 row, col, col_step, row_step)
                      + sum_side(board, board_rows, board_cols,
                                 row, col, -col_step, -row_step);
        }
    }
    return total;
}