#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"
#include "gapbuffer.h"

int main(void)
{
	enable_raw_mode();	
	PagedBuffer *pb = gap_init(512);
	char ch;
	while (read(STDIN_FILENO, &ch, 1) > 0)
	{
		if (ch == 'q') {break;} 

		//if (key_manag(ch)==1) {continue;}

		switch (key_manag(ch)){
			case KEY_NONE:
				text_input(pb,ch);
				printf("%c",ch);
				fflush(stdout);
				break;
			case KEY_IGNORE:break;
			case KEY_TAB:
				printf("\t");
				fflush(stdout);
				break;
			case KEY_ENTER:break;
			case KEY_BACKSPACE:
				gap_backspase(pb);
				printf("\b \b");
				fflush(stdout);	
				break;

			case KEY_UP:break;
			case KEY_DOWN:break;
			case KEY_RIGHT:
				gap_right(pb);
				break;
			case KEY_LEFT:
				gap_left(pb);
				break;


			case KEY_RKM:break;
			case KEY_MKM:break;
			case KEY_LKM:break;
			case KEY_WHEEL_UP:break;			
			case KEY_WHEEL_DOWN:break;
		}







		//key_manag(ch);
		
		//text_input(pb,ch);
		//printf("%c",ch);
		//fflush(stdout);
	}

	FILE *fp = fopen("/home/ivan/it/c/qwe_text_editor/test_folder/new_file", "w");
	if (fp != NULL) 
	{
		for (size_t i = 0; i < pb->num_page; i++) 
		{
			fwrite(pb->pages[i]->buffer, sizeof(char), pb->pages[i]->gap_start, fp);
			fwrite(pb->pages[i]->buffer+pb->pages[i]->gap_end, sizeof(char), pb->capacity-pb->pages[i]->gap_end, fp);
		}
	fclose(fp);
	}
	
	gap_free(pb);
	disable_raw_mode();
	return 0;
}
