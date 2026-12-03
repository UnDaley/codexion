NAME	= codexion
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread

SRCS	= codexion.c parse.c time.c init.c cleanup.c log.c coder.c
OBJS	= $(SRCS:.c=.o) 

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re