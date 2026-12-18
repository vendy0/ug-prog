NAME		= bsq
CC			= gcc
CFLAGS		= -Wall -Wextra -Werror
FILENAME	= srcs/main.c

SRCS = $(wildcard srcs/*.c)

all: $(NAME)

$(NAME): $(FILENAME)
	$(CC) $(CFLAGS) $(FILENAME) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

run: all
	./$(NAME)

.PHONY: all clean fclean re run