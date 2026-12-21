#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"
#include "gapbuffer.h"

int main(void)
{
	enable_raw_mode();	
	PagedBuffer *pb = gap_init(1024);
	char ch;
	while (read(STDIN_FILENO, &ch, 1) > 0)
	{
		if (ch == 'q') {break;} 

		//if (key_manag(ch)==1) {continue;}

		key_manag(ch);
		
		text_input(pb,ch);
		printf("%c",ch);
		fflush(stdout);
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
