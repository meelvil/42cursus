
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD
HEADER = -I .

NAME = push_swap
BONUS_NAME = checker

COMMON_SOURCES = src/errors.c \
		actions/pushstacks.c actions/revrotastacks.c actions/rotastacks.c \
		actions/swapstacks.c actions/utils.c \
		checks/stacks.c checks/flags.c checks/disorder.c \
		checks/bench.c

PUSH_SWAP_SOURCES = src/main.c \
		algos/bubble_sort.c algos/chunk_sort.c \
		algos/radix_sort.c algos/dispatcher.c \
		algos/rank_replace.c \

BONUS_SOURCES = src/main_checker.c \
		src/get_next_line.c \
		src/get_next_line_utils.c \
		checks/checker_instructions.c

SOURCES = $(COMMON_SOURCES) $(PUSH_SWAP_SOURCES)
BONUS_SRCS = $(COMMON_SOURCES) $(BONUS_SOURCES)

OBJECTS = $(SOURCES:.c=.o)
BONUS_OBJECTS = $(BONUS_SRCS:.c=.o)

DEPS = $(OBJECTS:.o=.d) $(BONUS_OBJECTS:.o=.d)

all: $(NAME)

bonus: $(BONUS_NAME)

%.o: %.c Makefile includes/push_swap.h includes/ft_printf.h includes/get_next_line.h
	$(CC) $(CFLAGS) $(HEADER) -c $< -o $@

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) libftprintf.a -o $@

$(BONUS_NAME): $(BONUS_OBJECTS)
	$(CC) $(CFLAGS) $(BONUS_OBJECTS) libftprintf.a -o $@

clean:
	rm -f $(OBJECTS) $(BONUS_OBJECTS) $(DEPS)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re

-include $(DEPS)
