NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -I.
LIBFT = libft/libft.a
SRC = src/main.c parsing/parsing_input.c parsing/stack_utils.c \
      algorithm/operations.c algorithm/operations_2.c algorithm/operations_3.c \
      algorithm/operations_utils.c algorithm/sort_utils.c algorithm/sort_moves.c \
      algorithm/simple.c algorithm/medium.c algorithm/bench.c \
      printf/ft_printf.c printf/ft_printf_utils.c printf/ft_printf_utils_2.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $@

$(LIBFT): $(wildcard libft/*.c) libft/Makefile libft.h push_swap.h ft_printf.h
	$(MAKE) -C libft

%.o: %.c push_swap.h libft.h ft_printf.h algorithm/sort.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	$(MAKE) -C libft clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean
	$(MAKE) all

test: all
	python3 tests/test_sort.py

.PHONY: all clean fclean re test
