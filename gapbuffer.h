#ifndef GAPBUFFER_H
#define GAPBUFFER_H

#include <stddef.h>

// alone page
typedef struct {
    char *buffer;       // data blocks
    size_t gap_start;
    size_t gap_end;
} Page;

// manager pegers
typedef struct {
    Page **pages;       // a pointer to a pointer that points to Page[]
    size_t num_page;
    size_t capacity;
    size_t active_page;
} PagedBuffer;

PagedBuffer* gap_init(size_t page_capacity);
void text_input(PagedBuffer *pb, char ch);
void gap_free(PagedBuffer *pb);

void gap_left(PagedBuffer *pb);
void gap_right(PagedBuffer *pb);
void gap_backspase(PagedBuffer *pb);



#endif
