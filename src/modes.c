#include "modes.h"

int Check(dictionary_t* dictionary, board_t* board, int row, int col, char* orientation,const char* word, int* points) //zwraca VALID lub INVALID, jeżeli inne niż VALID to points = -1
{
	*points = -1;
	// czy należy do słownika
	int present_in_dictionary = 0;
	for (int d = 0; d < dictionary->word_count; d++)
	{
		if (strcmp(word, dictionary->words[d]) == 0)
		{
			present_in_dictionary = 1;
		}
	}
	if (present_in_dictionary == 0)
	{
		return INVALID;
	}
	//
	//czy zmieści się na planszy
	if (row <0 || col <0)
	{
		return INVALID;
	}
	int len = -1;
	if (word != NULL)
	{
		len = strlen(word);
		if (orientation == 'H')
		{
			if (row + len > board->row_count) return INVALID;
		}
		else if (orientation == 'V')
		{
			if (col + len > board->col_count) return INVALID;
		}
		else
		{
			return INVALID;
		}
	}
	else return INVALID;
	//
	//czy dodawana jest jakakolwiek litera
	int added_letters = 0;
	if (orientation == 'H')
	{
		for (int c = 0; c < len; c++)
		{
			if (board->cells[row][c + col] == '.')
			{
				added_letters++;

				board->cells[row][c + col] = word[c];
			}

			else if (board->cells[row][c + col] != word[c])
				return INVALID;
		}
	}
	if (orientation == 'V')
	{
		for (int r = 0; r < len; r++)
		{
			if (board->cells[r + row][col] == '.')
			{
				added_letters++;
				board->cells[r + row][col] = word[r];
			}
			else if (board->cells[r + row][col] != word[r])
				return INVALID;
		}
	}
	
	if (added_letters == 0)
	{
		return INVALID;
	}
	//
	//czy są tworzone tylko legalne wyrazy
	char** words_to_check;
	if (orientation == 'H')
	{
		int r_start = 0;
		int r_end = board->col_count;
		for (int i = row; i >= 0; i--)
		{
			if (board->cells[i][col] == '.')
			{
				r_start = i;
			}
		}
		for (int i = row+len; i < board->row_count; i++)
		{
			if (board->cells[i][col] == '.')
			{
				r_end = i;
			}
		}
		for (int j = 0; j < len; j++)
		{
			int c_start = 0;
			int c_end = board->row_count;
			for (int i = row; i >= 0; i--)
			{
				if (board->cells[i][col] == '.')
				{
					r_start = i;
				}
			}
			for (int i = row + len; i < board->row_count; i++)
			{
				if (board->cells[i][col] == '.')
				{
					r_end = i;
				}
			}
		}
	}
	return VALID;
}