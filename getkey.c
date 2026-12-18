#include "input.h"

int init_input(t_input *in)
{
    struct termios new_term;
    Screen *scr;

    in->dpy = XOpenDisplay(NULL);
    if (!in->dpy)
        return (0);

    scr = DefaultScreenOfDisplay(in->dpy);
    in->center_x = scr->width / 2;
    in->center_y = scr->height / 2;
    in->mouse_dx = 0;
    in->mouse_dy = 0;
    in->mouse_mask = 0;
    in->prev_mask = 0;

    in->tty_ok = (tcgetattr(STDIN_FILENO, &in->old_term) == 0);
    if (in->tty_ok)
    {
        new_term = in->old_term;
        new_term.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &new_term);
    }

    XWarpPointer(in->dpy, None, DefaultRootWindow(in->dpy),
        0, 0, 0, 0, in->center_x, in->center_y);
    XFixesHideCursor(in->dpy, DefaultRootWindow(in->dpy));
    XFlush(in->dpy);

    return (1);
}

void    update_input(t_input *in)
{
    Window          root_ret;
    Window          child_ret;
    int             x;
    int             y;
    int             win_x;
    int             win_y;
    unsigned int    mask;

    XQueryKeymap(in->dpy, in->keys);
    XQueryPointer(in->dpy, DefaultRootWindow(in->dpy),
        &root_ret, &child_ret, &x, &y, &win_x, &win_y, &mask);
    in->mouse_dx = x - in->center_x;
    in->mouse_dy = y - in->center_y;
    in->prev_mask = in->mouse_mask;
    in->mouse_mask = mask;
    XWarpPointer(in->dpy, None, DefaultRootWindow(in->dpy),
        0, 0, 0, 0, in->center_x, in->center_y);
    XFlush(in->dpy);
}

/* Bouton maintenu enfoncé (Button1Mask, Button2Mask, Button3Mask) */
int is_button_down(t_input *in, unsigned int button_mask)
{
    return ((in->mouse_mask & button_mask) != 0);
}

/* Vrai uniquement à la frame où le bouton vient d'être pressé */
int is_button_pressed(t_input *in, unsigned int button_mask)
{
    return ((in->mouse_mask & button_mask) != 0
        && (in->prev_mask & button_mask) == 0);
}

int is_key_down(t_input *in, KeySym ks)
{
    KeyCode kc;

    kc = XKeysymToKeycode(in->dpy, ks);
    if (kc == 0)
        return (0);
    return ((in->keys[kc >> 3] & (1 << (kc & 7))) != 0);
}

void    close_input(t_input *in)
{
    if (in->tty_ok)
    {
        tcflush(STDIN_FILENO, TCIFLUSH);
        tcsetattr(STDIN_FILENO, TCSANOW, &in->old_term);
    }
    if (in->dpy)
    {
        XFixesShowCursor(in->dpy, DefaultRootWindow(in->dpy));
        XFlush(in->dpy);
        XCloseDisplay(in->dpy);
    }
}