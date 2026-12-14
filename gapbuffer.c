#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "gapbuffer.h"
  
PagedBuffer* gap_init(size_t page_capacity)
{
    PagedBuffer *pb = malloc(sizeof(PagedBuffer));
    if (pb == NULL) return NULL;


    pb->capacity = page_capacity;
    pb->num_page = 1;
    pb->active_page = 0;

    pb->pages = malloc(sizeof(Page*));
    if (pb->pages == NULL)
    {
        free(pb);
        return NULL;
    }

    pb->pages[0] = malloc(sizeof(Page));
    if (pb->pages[0] == NULL)
    {
        free(pb->pages);
        free(pb);
        return NULL;
    }

    pb->pages[0]->buffer = malloc(page_capacity * sizeof(char));
    if (pb->pages[0]->buffer == NULL)
    {
        free(pb->pages[0]);
        free(pb->pages);
        free(pb);
        return NULL;
    }

    pb->pages[0]->gap_start = 0;
    pb->pages[0]->gap_end = page_capacity;

    return pb;
}

void text_input(PagedBuffer *pb, char ch)
{
    if (pb == NULL) {return;}

    Page *current = pb->pages[pb->active_page];

    if (current->gap_start < current->gap_end)
    {
        current->buffer[current->gap_start] = ch;
        current->gap_start++;
    }
    else
    {

        printf("\n[Page %zu full! Space allocation needed]\n", pb->active_page);
    }
}

void gap_free(PagedBuffer *pb)
{
    if (pb == NULL) return;

    for (size_t i = 0; i < pb->num_page; i++) {
        if (pb->pages[i]) {
            free(pb->pages[i]->buffer);
            free(pb->pages[i]);
        }
    }
    free(pb->pages);
    free(pb);
}
