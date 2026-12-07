CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD

SOURCES = src/main.c src/errors.c \
		actions/pushstacks.c actions/revrotastacks.c actions/rotastacks.c \
		actions/swapstacks.c actions/utils.c \
		checks/stacks.c checks/disorder.c checks/flags.c \
		algos/bubble_sort.c algos/chunk.c algos/radix.c \

OBJECTS = $(SOURCES:.c=.o)
DEPS = $(SOURCES:.c=.d)

NAME = push_swap

HEADER = -I .

all: $(NAME)

%.o: %.c includes/push_swap.h includes/ft_printf.h
	$(CC) $(CFLAGS) $(HEADER) -c $< -o $@

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) libftprintf.a -o $@

clean:
	rm -f $(OBJECTS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)
