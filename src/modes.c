#include "modes.h"
#include "score.h"
#include <stdlib.h>

int Check(dictionary_t* dictionary, board_t* board, int row, int col, int orientation,const char* word, int* points) //zwraca VALID lub INVALID, jeżeli inne niż VALID to points = -1
{
	*points = -1;
	int len = -1;
	row--; //zmiana na indeksy od 0
	col--; //zmiana na indeksy od 0
	if (word == NULL)
	{
		printf("brak slowa.\n");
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
		printf("Slowo nie nalezy do slownika.\n");
		return INVALID;
	}
	//
	//czy zmieści się na planszy
	if (row <0 || col <0 || row >= board->row_count || col >= board->col_count)
	{
		printf("Niepoprawne wspolrzedne.\n");
		return INVALID;
	}
	if (orientation == HORIZONTAL)
	{
		if (row + len > board->row_count) 
		{
			printf("slowo nie miesci sie na planszy.\n");
			return INVALID;
		}
	}
	else if (orientation == VERTICAL)
	{
		if (col + len > board->col_count) 
		{
			printf("slowo nie miesci sie na planszy.\n");
			return INVALID;
		}
	}
	else
	{
		printf("Niepoprawna orientacja.\n");
		return INVALID;
	}
	
	int pts = score(*board, word, orientation == HORIZONTAL ? (char)'H' : (char)'V', col + 1, row + 1);
	//
	//czy dodawana jest jakakolwiek litera oraz jakie litery są dodawane
	int added_letters = 0;
	char used_letters[MAX_AVAILABLE_LETTERS + 1] = { 0 };
	if (orientation == HORIZONTAL)
	{
		for (int c = 0; c < len; c++)
		{
			if (board->cells[row][c + col] == '.')
			{
				used_letters[added_letters] = word[c];
				added_letters++;

				board->cells[row][c + col] = word[c];
			}

			else if (board->cells[row][c + col] != word[c])
			{
				printf("slowo nie pasuje do planszy (%d, %d).\n", row, c + col);
				return INVALID;
			}
		}
	}
	if (orientation == VERTICAL)
	{
		for (int r = 0; r < len; r++)
		{
			if (board->cells[r + row][col] == '.')
			{
				used_letters[added_letters] = word[r];
				added_letters++;
				board->cells[r + row][col] = word[r];
			}
			else if (board->cells[r + row][col] != word[r])
			{
				printf("slowo nie pasuje do planszy (%d, %d).\n", r + row, col);
				return INVALID;
			}
		}
	}
	
	if (added_letters == 0)
	{
		printf("Nie dodano żadnych liter.\n");
		return INVALID;
	}
	for (int i = 0; i < added_letters; i++)
	{
		for (int j = 0; j < strlen(board->available_letters); j++)
		{
			if (used_letters[i] == board->available_letters[j])
			{
				break;
			}
			else if (j == strlen(board->available_letters) - 1)
			{
				printf("Nie masz litery %c w dostepnych literach.\n", used_letters[i]);
				return INVALID;
			}
		}
	}
	
	//

	//czy przed i po słowie są kropki lub koniec planszy
	if (orientation == HORIZONTAL)
	{
		if (col > 0 && board->cells[row][col - 1] != '.')
		{
			printf("slowo przylega do innej litery (przed).\n");
			return INVALID;
		}
		if (col + len < board->col_count && board->cells[row][col + len] != '.')
		{
			printf("slowo przylega do innej litery (po).\n");
			return INVALID;
		}
	}
	else if (orientation == VERTICAL)
	{
		if (row > 0 && board->cells[row - 1][col] != '.')
		{
			printf("slowo przylega do innej litery (przed).\n");
			return INVALID;
		}
		if (row + len < board->row_count && board->cells[row + len][col] != '.')
		{
			printf("slowo przylega do innej litery (po).\n");
			return INVALID;
		}
	}
	//
	//czy są tworzone pobocznie tylko legalne wyrazy
	char** words_to_check = calloc((size_t)len, sizeof *words_to_check);
	if (words_to_check == NULL)
	{
		printf("Blad alokacji pamieci.\n");
		return INVALID;
	}
	if (orientation == HORIZONTAL)
	{
		for (int c = 0; c < len; c++)
		{
			int start = row;
			int end = row;
			while (start > 0 && board->cells[start - 1][c + col] != '.')
			{
				start--;
			}
			while (end < board->row_count - 1 && board->cells[end + 1][c + col] != '.')
			{
				end++;
			}
			words_to_check[c] = calloc((size_t)(end - start + 2), sizeof(char));
		}
	}
	if (orientation == VERTICAL)
	{
		for (int r = 0; r < len; r++)
		{
			int start = col;
			int end = col;
			while (start > 0 && board->cells[r + row][start - 1] != '.')
			{
				start--;
			}
			while (end < board->col_count - 1 && board->cells[r + row][end + 1] != '.')
			{
				end++;
			}
			words_to_check[r] = calloc((size_t)(end - start + 2), sizeof(char));
		}
	}
	for (int i = 0; i < len; i++)
	{
		if (strlen(words_to_check[i]) >= 2 && lookup_word(words_to_check[i], dictionary) == -1)
		{
			printf("utworzono slowo, ktore nie nalezy do slownika.\n");
			free(words_to_check);
			return INVALID;
		}
	}
	free(words_to_check);
	*points = pts;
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
                      orientation, answer.word, &points) == VALID) {
                printf("%s VALID %d %d\n", answer.id, answer.declared_points, points); //poprawny ruch
            } else {
                printf("%s INVALID %d -\n", answer.id, answer.declared_points); //nie poprawny ruch
            }
        }
    }

    fclose(file);
    return status;
}