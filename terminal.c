#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

static struct termios orig_term ,term_qwe;
void enable_raw_mode(void)
{
	tcgetattr(STDIN_FILENO, &orig_term);
	term_qwe = orig_term;
	term_qwe.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
	term_qwe.c_iflag &= ~(IXON | IXOFF | ISTRIP);
	term_qwe.c_oflag |= (ONLCR);
	term_qwe.c_cflag &= ~CSIZE;
	term_qwe.c_cflag |= (CS8);
	tcsetattr(STDIN_FILENO, TCSANOW, &term_qwe);

	printf("\033[5 q");
	printf("\033[?1000h");
	printf("\033[?1006h");
	fflush(stdout);

}

void disable_raw_mode(void)
{
	printf("\033[?1006l");
	printf("\033[?1000l");
	printf("\033[0 q");
	fflush(stdout);

	tcsetattr(STDIN_FILENO, TCSANOW, &orig_term);
}

int mousef(char ch)
{
	static int button = 0, mouse_x = 0, mouse_y = 0;
	static char buf[32];
	static int buf_len = 0;
	static int escape = 0;

	if (ch == 27) 
	{
		escape = 1;
		buf_len = 0;
		return 1;
	}

	if (escape) 
	{

		if (buf_len < (int)sizeof(buf) - 1) {buf[buf_len++] = ch;}
		else {escape = 0;}


		if (ch == 'M' || ch == 'm') 
		{
			buf[buf_len] = '\0'; 

			if (buf_len > 2 && buf[0] == '[' && buf[1] == '<') 
			{
				if (sscanf(&buf[2], "%d;%d;%d", &button, &mouse_x, &mouse_y) == 3)
				{
					printf("\rmouse button=%d x=%d y=%d", button, mouse_x, mouse_y);
					fflush(stdout);
				}
			}
			escape = 0;
			return 1;
		}
		return 1;
	}
	return 0;
}
