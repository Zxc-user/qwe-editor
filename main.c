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

		if (mousef(ch)==1) {continue;}
		
		text_input(pb,ch);
		printf("%c",ch);
		fflush(stdout);
	}

	gap_free(pb);
	disable_raw_mode();
	return 0;
}
