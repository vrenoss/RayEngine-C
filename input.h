#ifndef INPUT_H
# define INPUT_H

# include <X11/Xlib.h>
# include <X11/keysym.h>
# include <termios.h>
# include <unistd.h>

typedef struct s_input
{
	Display			*dpy;
	struct termios	old_term;
	char			keys[32];
	int				tty_ok;
}	t_input;

int		init_input(t_input *in);
void	update_input(t_input *in);
int		is_key_down(t_input *in, KeySym ks);
void	close_input(t_input *in);

#endif
