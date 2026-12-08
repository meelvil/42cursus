CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD

SOURCES = src/main.c src/errors.c \
		actions/pushstacks.c actions/revrotastacks.c actions/rotastacks.c \
		actions/swapstacks.c actions/utils.c \
		checks/stacks.c checks/disorder.c checks/flags.c \
		algos/bubble_sort.c algos/chunk_sort.c algos/radix_sort.c \
		algos/dispatcher.c algos/rank_replace.c\
		ft_printf/ft_printf.c ft_printf/ft_format.c ft_printf/ft_printadress.c \
		ft_printf/ft_putchar.c ft_printf/ft_puthex.c ft_printf/ft_putnbr.c \
		ft_printf/ft_putstr.c ft_printf/ft_putunsignednbr.c

OBJECTS = $(SOURCES:.c=.o)
DEPS = $(SOURCES:.c=.d)

NAME = push_swap

HEADER = -I . -I includes

all: $(NAME)

%.o: %.c Makefile includes/push_swap.h includes/ft_printf.h
	$(CC) $(CFLAGS) $(HEADER) -c $< -o $@

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

clean:
	rm -f $(OBJECTS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)
