#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

int main(void)
{
	enable_raw_mode();	

	char ch;

	while (read(STDIN_FILENO, &ch, 1) > 0)
	{
		if (ch == 'q') {break;} 
		mousef(ch);
		printf("%c",ch);
		fflush(stdout);
		
	}

	disable_raw_mode();
	return 0;

}
