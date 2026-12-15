#include "input.h"

int	init_input(t_input *in)
{
	struct termios	new_term;

	in->dpy = XOpenDisplay(NULL);
	if (!in->dpy)
		return (0);
	in->tty_ok = (tcgetattr(STDIN_FILENO, &in->old_term) == 0);
	if (in->tty_ok)
	{
		new_term = in->old_term;
		new_term.c_lflag &= ~(ICANON | ECHO);
		tcsetattr(STDIN_FILENO, TCSANOW, &new_term);
	}
	return (1);
}

void	update_input(t_input *in)
{
	XQueryKeymap(in->dpy, in->keys);
}

int	is_key_down(t_input *in, KeySym ks)
{
	KeyCode	kc;

	kc = XKeysymToKeycode(in->dpy, ks);
	if (kc == 0)
		return (0);
	return ((in->keys[kc >> 3] & (1 << (kc & 7))) != 0);
}

void	close_input(t_input *in)
{
	if (in->tty_ok)
	{
		tcflush(STDIN_FILENO, TCIFLUSH);
		tcsetattr(STDIN_FILENO, TCSANOW, &in->old_term);
	}
	if (in->dpy)
		XCloseDisplay(in->dpy);
}
