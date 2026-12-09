NAME	= customLib.a
CC		= gcc
CFLAGS	= -Wall -Wextra -Werror -I includes
FILES	= 	custom_putchar.c \
			custom_strcmp.c \
			custom_strlen.c \
			custom_putstr.c \
			custom_swap.c
SRCS	= $(addprefix srcs/, $(FILES))
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re