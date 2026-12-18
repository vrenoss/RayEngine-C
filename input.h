#ifndef INPUT_H
# define INPUT_H

# include <X11/Xlib.h>
# include <X11/keysym.h>
# include <X11/extensions/Xfixes.h>
# include <termios.h>
# include <unistd.h>

typedef struct s_input
{
    Display         *dpy;
    char            keys[32];
    struct termios  old_term;
    int             tty_ok;
    int             mouse_x;
    int             mouse_y;
    int             mouse_dx;
    int             mouse_dy;
    int             center_x;
    int             center_y;
    unsigned int    mouse_mask;
    unsigned int    prev_mask;
}   t_input;

int     init_input(t_input *in);
void    update_input(t_input *in);
int     is_key_down(t_input *in, KeySym ks);
int     is_button_down(t_input *in, unsigned int button_mask);
int     is_button_pressed(t_input *in, unsigned int button_mask);
void    close_input(t_input *in);
int     get_key(void);

# define SENSITIVITY 0.001

#endif