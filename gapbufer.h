#ifndef GAPBUFFER_H
#define GAPBUFFER_H

#include <stddef.h>

typedef struct
{
    char *buffer;
    size_t capacity;
    size_t gap_start;
    size_t gap_end;
} GapBuffer;

GapBuffer* gap_init(size_t initial_capacity);
void text_input(GapBuffer *gb, char ch);

#endif 
