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
    }else if(pb->active_page < pb->num_page-1 && (pb->capacity-current->gap_end) <= (pb->pages[pb->active_page+1]->gap_end - pb->pages[pb->active_page+1]->gap_start)&&(pb->capacity - current->gap_end) > 0){
		
		while (pb->pages[pb->active_page+1]->gap_start>0){
			pb->pages[pb->active_page+1]->buffer[--pb->pages[pb->active_page+1]->gap_end] = pb->pages[pb->active_page+1]->buffer[--pb->pages[pb->active_page+1]->gap_start];
		}
		while(current->gap_end<pb->capacity){
			pb->pages[pb->active_page+1]->buffer[pb->pages[pb->active_page+1]->gap_start]=current->buffer[current->gap_end];
			pb->pages[pb->active_page+1]->gap_start++;
			current->gap_end++;
		}
        current->buffer[current->gap_start] = ch;
        current->gap_start++;
	}else{
	
		Page **tmp = realloc(pb->pages,(pb->num_page + 1) * sizeof(Page*));
		if(tmp==NULL){return;}
		pb->pages = tmp;

		for (size_t i = pb->num_page; i > pb->active_page + 1; i--){
			pb->pages[i] = pb->pages[i - 1];
		}
		
		pb->pages[pb->active_page+1] = malloc(sizeof(Page));
		
		if (pb->pages[pb->active_page+1] == NULL) {return;}




		
		pb->pages[pb->active_page+1]->buffer = malloc(pb->capacity * sizeof(char));

		if (pb->pages[pb->active_page+1]->buffer == NULL){
			free(pb->pages[pb->active_page+1]);
			return;
		}
		
		pb->pages[pb->active_page+1]->gap_start = 0;// инициализация зазора 
		pb->pages[pb->active_page+1]->gap_end = pb->capacity;// инициализация зазора
		pb->num_page++;// добавляем 1 страницу к счетчику страниц 
		pb->active_page++;// переключаем активную страницу

		pb->pages[pb->active_page]->buffer[0] = ch;
		pb->pages[pb->active_page]->gap_start++;

	
	}
}
    /*{
        Page **tmp = realloc(pb->pages, (pb->num_page + 1) * sizeof(Page*));//записываем в переменную чтоб данные не стерлись 
        if (tmp == NULL) {return;}
        pb->pages = tmp;
		
		pb->pages[pb->num_page] = malloc(sizeof(Page));// выделяем стркутуру под нвый блок 
		if (pb->pages[pb->num_page] == NULL) {return;}
		
		pb->pages[pb->num_page]->buffer = malloc(pb->capacity * sizeof(char));// выделяем место под буфер блока 
		if (pb->pages[pb->num_page]->buffer == NULL)
		{
			free(pb->pages[pb->num_page]);
			return;
		}
		
		pb->pages[pb->num_page]->gap_start = 0;// инициализация зазора 
		pb->pages[pb->num_page]->gap_end = pb->capacity;// инициализация зазора
		pb->num_page++;// добавляем 1 страницу к счетчику страниц 
		pb->active_page++;// переключаем активную страницу

		pb->pages[pb->active_page]->buffer[0] = ch;
		pb->pages[pb->active_page]->gap_start++;
		//printf("|");
    }*/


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

void gap_left(PagedBuffer *pb){

	if (pb == NULL) {return;}
    Page *current = pb->pages[pb->active_page];
	if (current== NULL) {return;}

///*
    if (current->gap_start == 0){
		if (pb->active_page == 0) {return;}
		pb->active_page--;
		current = pb->pages[pb->active_page];
		
		while (current->gap_end < pb->capacity){
			
			current->buffer[current->gap_start++] = current->buffer[current->gap_end++];
		}

        if (current->gap_start == 0) { return; }
    }
//*/
	current->buffer[current->gap_end-1]=current->buffer[current->gap_start-1];
	current->gap_end--;
	current->gap_start--;
	printf("\033[D");
	fflush(stdout);

	while(current->gap_start > 0 &&((unsigned char)current->buffer[current->gap_start-1]& 0xC0) == 0x80){
		current->buffer[current->gap_end-1]=current->buffer[current->gap_start-1];
		current->gap_end--;
		current->gap_start--;

		if((current->buffer[current->gap_start-1] & 0xC0) == 0xC0){
			current->buffer[current->gap_end-1]=current->buffer[current->gap_start-1];
			current->gap_end--;
			current->gap_start--;
		
		
		}
		
	}
}


void gap_right(PagedBuffer *pb){
	if (pb == NULL) {return;}
    Page *current = pb->pages[pb->active_page];
	if (current== NULL) {return;}

	
	if (current->gap_end >= pb->capacity){
		if (pb->active_page+1 >= pb->num_page){return;}
		pb->active_page++;
		current = pb->pages[pb->active_page];
	
		while (current->gap_start>0){

			current->buffer[--current->gap_end] = current->buffer[--current->gap_start];
		}
		if (current->gap_end >= pb->capacity) {return;}
	
	
	}



	current->buffer[current->gap_start]=current->buffer[current->gap_end];
	current->gap_start++;
	current->gap_end++;
	printf("\033[C");
	fflush(stdout);
	while(current->gap_end < pb->capacity  &&((unsigned char)current->buffer[current->gap_end]& 0xC0) == 0x80){
		current->buffer[current->gap_start]=current->buffer[current->gap_end];
		current->gap_start++;
		current->gap_end++;
	}
}

void gap_backspase(PagedBuffer *pb){
	if (pb == NULL) {return;}
	Page *current = pb->pages[pb->active_page];
	if (current == NULL) {return;}


	    if (current->gap_start == 0){
		if (pb->active_page == 0) {return;}
		pb->active_page--;
		current = pb->pages[pb->active_page];
		
		while (current->gap_end < pb->capacity){
			
			current->buffer[current->gap_start++] = current->buffer[current->gap_end++];
		}

        if (current->gap_start == 0) { return; }
    }


	current->gap_start--;
	
	while(current->gap_start > 0 &&((unsigned char)current->buffer[current->gap_start]& 0xC0) == 0x80){
		current->gap_start--;
	}
}








