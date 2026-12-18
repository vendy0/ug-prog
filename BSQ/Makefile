NAME	= bsq
CC		= gcc
CFLAGS	= -Wall -Wextra -Werror -I includes
# FILES	= 	custom_putchar.c \
# 			custom_strcmp.c \
# 			custom_strlen.c \
# 			custom_putstr.c \
# 			custom_swap.c

SRCS = $(wildcard srcs/*.c)
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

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