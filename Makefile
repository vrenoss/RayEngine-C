NAME    = game

CC      = cc
CFLAGS  = -Wall -Wextra -Werror -O2
LDFLAGS = -lX11 -lXfixes -lm

SRCS    = $(wildcard *.c)
OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re