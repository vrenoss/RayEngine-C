#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

int get_key(void)
{
    struct termios old;
    struct termios new;
    char c;
    int old_flags;

    tcgetattr(STDIN_FILENO, &old);
    new = old;
    new.c_lflag &= ~(ICANON | ECHO);
    new.c_cc[VMIN] = 0;
    new.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new);

    old_flags = fcntl(STDIN_FILENO, F_GETFL);
    fcntl(STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);

    if (read(STDIN_FILENO, &c, 1) <= 0)
        c = 0;

    fcntl(STDIN_FILENO, F_SETFL, old_flags);
    tcsetattr(STDIN_FILENO, TCSANOW, &old);

    return (c);
}