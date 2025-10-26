#include "snake.h"

#include <termios.h>
#include <unistd.h>

void enable_raw_mode(struct termios *orig)
{
	struct termios raw;
	tcgetattr(STDIN_FILENO, orig);
	raw = *orig;
	raw.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disable_raw_mode(struct termios *orig)
{
	tcsetattr(STDIN_FILENO, TCSAFLUSH, orig);
}