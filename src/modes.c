#include "modes.h"
#include "score.h"
#include <stdlib.h>

int Check(dictionary_t* dictionary, const board_t* board_to_copy, int row, int col, int orientation,const char* word, int* points, int log_mode) //zwraca VALID lub INVALID, jeżeli inne niż VALID to points = -1
{
	//glebokie kopiowanie planszy, aby nie modyfikować oryginalnej planszy
	board_t board = *board_to_copy;
    board.cells = malloc((size_t)board.row_count * sizeof(*board.cells));

    if (board.cells == NULL)
    {
        if (log_mode == PRINT_LOG)
        {
            printf("Blad alokacji pamieci.\n");
        }
        return INVALID;
    }

    for (int i = 0; i < board.row_count; i++)
    {
        board.cells[i] = malloc((size_t)(board.col_count + 1));

        if (board.cells[i] == NULL)
        {
            for (int j = 0; j < i; j++)
                free(board.cells[j]);

            free(board.cells);
            return INVALID;
        }

        memcpy(board.cells[i], board_to_copy->cells[i], board.col_count + 1);
    }
	//

	*points = -1;
	int len = -1;
	int row_index = row - 1; //zmiana na indeksy od 0
	int col_index = col - 1; //zmiana na indeksy od 0
	if (word == NULL)
	{
		if (log_mode == PRINT_LOG)
		{
			printf("brak slowa.\n");
		}
		return INVALID;
	}
	len = strlen(word);
	
	
	// czy należy do słownika
	int present_in_dictionary = -1;
	for (int d = 0; d < dictionary->word_count; d++)
	{
		if (strcmp(word, dictionary->words[d]) == 0)
		{
			present_in_dictionary = 0;
		}
	}
	if (present_in_dictionary == -1)
	{
		if (log_mode == PRINT_LOG)
		{
			printf("Slowo nie nalezy do slownika.\n");
		}
		return INVALID;
	}
	//
	//czy zmieści się na planszy
	if (row_index <0 || col_index <0 || row_index >= board.row_count || col_index >= board.col_count)
	{
		if (log_mode == PRINT_LOG)
		{
			printf("Niepoprawne wspolrzedne.\n");
		}
		return INVALID;
	}
	if (orientation == HORIZONTAL)
	{
		if (col_index + len > board.col_count) 
		{
			if (log_mode == PRINT_LOG)
			{
				printf("slowo nie miesci sie na planszy.\n");
			}
			return INVALID;
		}
	}
	else if (orientation == VERTICAL)
	{
		if (row_index + len > board.row_count) 
		{
			if (log_mode == PRINT_LOG)
			{
				printf("slowo nie miesci sie na planszy.\n");
			}
			return INVALID;
		}
	}
	else
	{
		if (log_mode == PRINT_LOG)
		{
			printf("Niepoprawna orientacja.\n");
		}
		return INVALID;
	}
	//
	
	//czy dodawana jest jakakolwiek litera oraz jakie litery są dodawane
	int added_letters = 0;
	char used_letters[MAX_AVAILABLE_LETTERS + 1] = { 0 };
	if (orientation == HORIZONTAL)
	{
		for (int c = 0; c < len; c++)
		{
			if (board.cells[row_index][c + col_index] == '.')
			{
				used_letters[added_letters] = word[c];
				added_letters++;

				board.cells[row_index][c + col_index] = word[c];
			}

			else if (board.cells[row_index][c + col_index] != word[c])
			{
				if (log_mode == PRINT_LOG)
				{
					printf("slowo nie pasuje do planszy (%d, %d).\n", row_index, c + col_index);
				}
				return INVALID;
			}
		}
	}
	if (orientation == VERTICAL)
	{
		for (int r = 0; r < len; r++)
		{
			if (board.cells[r + row_index][col_index] == '.')
			{
				used_letters[added_letters] = word[r];
				added_letters++;
				board.cells[r + row_index][col_index] = word[r];
			}
			else if (board.cells[r + row_index][col_index] != word[r])
			{
				if (log_mode == PRINT_LOG)
				{
					printf("slowo nie pasuje do planszy (%d, %d).\n", r + row_index, col_index);
				}
				return INVALID;
			}
		}
	}
	
	if (added_letters == 0)
	{
		if (log_mode == PRINT_LOG)
		{
			printf("Nie dodano żadnych liter.\n");
		}
		return INVALID;
	}
	for (int i = 0; i < added_letters; i++)
	{
		char letter = used_letters[i];
		int available_count = 0;
		int used_count = 0;

		for (int j = 0; board.available_letters[j] != '\0'; j++)
		{
			if (board.available_letters[j] == letter)
				available_count++;
		}

		for (int j = 0; j < i; j++)
		{
			if (used_letters[j] == letter)
				used_count++;
		}

		if (used_count >= available_count)
		{
			if (log_mode == PRINT_LOG)
			{
				printf("Nie masz litery %c w dostepnych literach.\n", letter);
			}
			return INVALID;
		}
	}
	
	//

	//czy przed i po słowie są kropki lub koniec planszy
	if (orientation == HORIZONTAL)
	{
		if (col_index > 0 && board.cells[row_index][col_index - 1] != '.')
		{
			if (log_mode == PRINT_LOG)
			{
				printf("slowo przylega do innej litery (przed).\n");
			}
			return INVALID;
		}
		if (col_index + len < board.col_count && board.cells[row_index][col_index + len] != '.')
		{
			if (log_mode == PRINT_LOG)
			{
				printf("slowo przylega do innej litery (po).\n");
			}
			return INVALID;
		}
	}
	else if (orientation == VERTICAL)
	{
		if (row_index > 0 && board.cells[row_index - 1][col_index] != '.')
		{
			if (log_mode == PRINT_LOG)
			{
				printf("slowo przylega do innej litery (przed).\n");
			}
			return INVALID;
		}
		if (row_index + len < board.row_count && board.cells[row_index + len][col_index] != '.')
		{
			if (log_mode == PRINT_LOG)
			{
				printf("slowo przylega do innej litery (po).\n");
			}
			return INVALID;
		}
	}
	//
	//czy są tworzone pobocznie tylko legalne wyrazy oraz czy wogule ma sąsiedztwo z innymi literami
	char** words_to_check = calloc((size_t)len, sizeof *words_to_check);
	if (words_to_check == NULL)
	{
		if (log_mode == PRINT_LOG)
		{
			printf("Blad alokacji pamieci.\n");
		}
		return INVALID;
	}
	
	int at_least_one_neighbor = 0;
	if (orientation == HORIZONTAL)
	{
		for (int c = 0; c < len; c++)
		{
			int start = row_index;
			int end = row_index;
			while (start > 0 && board.cells[start - 1][c + col_index] != '.')
			{
				start--;
			}
			while (end < board.row_count - 1 && board.cells[end + 1][c + col_index] != '.')
			{
				end++;
			}
			words_to_check[c] = calloc((size_t)(end - start + 2), sizeof(char));
			if (words_to_check[c] == NULL)
			{
				if (log_mode == PRINT_LOG)
				{
					printf("Blad alokacji pamieci.\n");
				}
				for (int i = 0; i < c; i++)
					free(words_to_check[i]);
				free(words_to_check);
				return INVALID;
			}
			for (int r = start; r <= end; r++)
			{
				words_to_check[c][r - start] = board.cells[r][c + col_index];
			}
			if (start != end)
			{
				at_least_one_neighbor = 1;
			}
		}
	}
	if (orientation == VERTICAL)
	{
		for (int r = 0; r < len; r++)
		{
			int start = col_index;
			int end = col_index;
			while (start > 0 && board.cells[r + row_index][start - 1] != '.')
			{
				start--;
			}
			while (end < board.col_count - 1 && board.cells[r + row_index][end + 1] != '.')
			{
				end++;
			}
			words_to_check[r] = calloc((size_t)(end - start + 2), sizeof(char));
			if (words_to_check[r] == NULL)
			{
				if (log_mode == PRINT_LOG)
				{
					printf("Blad alokacji pamieci.\n");
				}
				for (int i = 0; i < r; i++)
					free(words_to_check[i]);
				free(words_to_check);
				return INVALID;
			}
			for (int c = start; c <= end; c++)
			{
				words_to_check[r][c - start] = board.cells[r + row_index][c];
			}
			if (start != end)
			{
				at_least_one_neighbor = 1;
			}
		}
	}

	//czy przechodzi przez srodek jak plansza jest pusta
	if (is_board_empty(board_to_copy))
	{
    	if (board.cells[(board.row_count - 1) / 2][(board.col_count - 1) / 2] == '.')
    	{
        	if (log_mode == PRINT_LOG)
        	{
    	        printf("Slowo nie przechodzi przez srodek planszy.\n");
    	    }
    	    for (int i = 0; i < len; i++)
    	        free(words_to_check[i]);
    	    free(words_to_check);
    	    return INVALID;
    	}
    	at_least_one_neighbor = 1; 
	}

	if (added_letters < len)
	{
		at_least_one_neighbor = 1;
	}
	
	if (at_least_one_neighbor == 0)
	{
		if (log_mode == PRINT_LOG)
		{
			printf("Nie dodano żadnych liter sąsiadujących z innymi literami.\n");
		}
		for (int i = 0; i < len; i++)
			free(words_to_check[i]);
		free(words_to_check);
		return INVALID;
	}
	for (int i = 0; i < len; i++)
	{
		if (strlen(words_to_check[i]) >= 2 && lookup_word(words_to_check[i], dictionary) == -1)
		{
			if (log_mode == PRINT_LOG)
			{
				printf("utworzono slowo, ktore nie nalezy do slownika.\n");
			}
			for (int j = 0; j < len; j++)
				free(words_to_check[j]);
			free(words_to_check);
			return INVALID;
		}
	}
	for (int i = 0; i < len; i++)
		free(words_to_check[i]);
	free(words_to_check);
	*points = score(*board_to_copy, word, orientation == HORIZONTAL ? (char)'H' : (char)'V', col, row);
	return VALID;
}

int evaluate(dictionary_t *dictionary, board_t *board,
             const char *answers_path, int has_move) //zwraca 0 jak jest dobrze i -1 przy bledzie czytania
{
    FILE *file = fopen(answers_path, "r");
    if (file == NULL) {
        return -1;
    }

    answer_t answer;
    int status;

    while ((status = read_answer(file, &answer)) == 1) {
        if (answer.type == ANSWER_FORMAT_ERROR) {
            printf("%s INVALID - -\n", answer.id); //jak jest FORMAT_ERROR
        } else if (answer.type == ANSWER_PASS) {
            printf("%s %s - -\n", answer.id, has_move ? "INVALID" : "VALID"); //jak jest PASS
        } else {
            int orientation = (answer.direction == 'H') ? HORIZONTAL : VERTICAL;
            int points = 0;

            if (Check(dictionary, board, answer.row, answer.col,
                      orientation, answer.word, &points, SILENT) == VALID) {
                printf("%s VALID %d %d\n", answer.id, answer.declared_points, points); //poprawny ruch
            } else {
                printf("%s INVALID %d -\n", answer.id, answer.declared_points); //nie poprawny ruch
            }
        }
    }

    fclose(file);
    return status;
}

int solve(dictionary_t *dictionary, board_t *board, move_t *best_m, int *max_p)
{
	move_t* moves = malloc((size_t)(dictionary->word_count * board->row_count * board->col_count * 2) * sizeof(move_t));
	int possible_move_count = 0;
	if (moves == NULL)
	{
		printf("Blad alokacji pamieci.\n");
		return -1;
	}
	//generowanie wszystkich możliwych ruchówi ich punk
	for (int r = 0; r < board->row_count; r++)
	{
		for (int c = 0; c < board->col_count; c++)
		{
			for (int o = 0; o < 2; o++)
			{
				for (int w = 0; w < dictionary->word_count; w++)
				{
					int points;
					if (Check(dictionary, board, r + 1, c + 1, o, dictionary->words[w], &points, SILENT) == VALID)
					{
						//szybki test Check
						Check(dictionary, board, r + 1, c + 1, o, dictionary->words[w], &points, PRINT_LOG);
						//
						moves[possible_move_count].row = r + 1;
						moves[possible_move_count].col = c + 1;
						moves[possible_move_count].orientation = o;
						moves[possible_move_count].word = dictionary->words[w];
						moves[possible_move_count].points = points;
						possible_move_count++;
						printf("Znaleziono poprawny ruch: (%d, %d), orientacja: %s, slowo: %s, punkty: %d\n", r + 1, c + 1, (o == HORIZONTAL) ? "H" : "V", dictionary->words[w], points);
					}
				}
			}
		}
	}
	int max_points = -2;
	move_t best_move;
	for (int i = 0; i < possible_move_count; i++)
	{
		int points = moves[i].points;
		if (points > max_points)
		{
			max_points = points;
			best_move = moves[i];
			memcpy(best_move.word, moves[i].word, strlen(moves[i].word) + 1); // Skopiowanie słowa do struktury best_move
		}
	}
	free(moves);
	if (max_points < 0)
	{
		return ANSWER_PASS; //brak ruchu
	}
	else
	{
		*best_m = best_move;
		*max_p = max_points;
		return ANSWER_MOVE; //znaleziono ruch
	}
}