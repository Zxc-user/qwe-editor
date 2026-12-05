#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

static struct termios origTerm ,termQwe;
void enableRawMode(void)
{
	tcgetattr(STDIN_FILENO, &origTerm);
	termQwe = origTerm;
	termQwe.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
	termQwe.c_iflag &= ~(IXON | IXOFF | ISTRIP);
	termQwe.c_oflag |= (ONLCR);
	termQwe.c_cflag &= ~CSIZE;
	termQwe.c_cflag |= (CS8);
	tcsetattr(STDIN_FILENO, TCSANOW, &termQwe);

	printf("\033[5 q");
	printf("\033[?1000h");
	printf("\033[?1006h");
	fflush(stdout);

}

void disableRawMode(void)
{
	printf("\033[?1006l");
	printf("\033[?1000l");
	printf("\033[0 q");
	fflush(stdout);

	tcsetattr(STDIN_FILENO, TCSANOW, &origTerm);
}

void mouseF(char ch)
{
	static int button = 0, mouseXs = 0, mouseY = 0;
	static char buf[32];
	static int bufLen = 0;
	static int escape = 0;

	if (ch == 27) 
	{
		escape = 1;
		bufLen = 0;
		return;
	}

	if (escape) 
	{

		if (bufLen < (int)sizeof(buf) - 1) {buf[bufLen++] = ch;}
		else {escape = 0;}


		if (ch == 'M' || ch == 'm') 
		{
			buf[bufLen] = '\0'; 

			if (bufLen > 2 && buf[0] == '[' && buf[1] == '<') 
			{
				if (sscanf(&buf[2], "%d;%d;%d", &button, &mouseX, &mouseY) == 3)
				{
					printf("\rmouse button=%d x=%d y=%d", button, mouseX, mouseY);
					fflush(stdout);
				}
			}
			escape = 0;
		}
	}

}
