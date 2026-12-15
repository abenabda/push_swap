NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRC = ft_bzero.c ft_lstadd_back.c ft_lstadd_front.c ft_lstlast.c \
      ft_putchar_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_putstr_fd.c \
      ft_split.c ft_strlen.c ft_strncmp.c ft_strrchr.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	ar rcs $@ $(OBJ)

%.o: %.c ../libft.h ../push_swap.h ../ft_printf.h
	$(CC) -I.. $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
