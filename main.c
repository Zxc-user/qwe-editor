#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

int main(void)
{
	enableRawMode();	


	char ch;

	while (read(STDIN_FILENO, &ch, 1) > 0)
	{
		if (ch == 'q') {break;} 
		mouseF(ch);
		printf("%c",ch);
		fflush(stdout);
		
	}

	disableRawMode();
	return 0;

}
