#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct
{
    char* buffer;
    size_t capacity;
    size_t gap_start;
    size_t gap_end;
} gap_bufferf;


GapBuffer* gap_init(size_t initial_capacity)
{
    GapBuffer *gb = malloc(sizeof(GapBuffer));
    if (gb == NULL) {return NULL;}

    gb->buffer = malloc(initial_capacity * sizeof(char));
    if (gb->buffer == NULL)
    {
        free(gb);
        return NULL;
    }

	gb->capacity = initial_capacity;
	gb->gap_start = 0;
	gb->gap_end = initial_capacity;

    return gb;
}

void text_input(GapBuffer *gb, char ch)
{
    if (gb->gap_start < gb->gap_end)
    {
        gb->buffer[gb->gap_start] = ch;
        gb->gap_start++;
    }
}
    

