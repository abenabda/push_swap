# ************************************************************************** #
#                                                                            #
#                                                        :::      ::::::::   #
#   Makefile                                           :+:      :+:    :+:   #
#                                                    +:+ +:+         +:+     #
#   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        #
#                                                +#+#+#+#+#+   +#+           #
#   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             #
#   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       #
#                                                                            #
# ************************************************************************** #

NAME = push_swap
CHECKER = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror

LIBFT = libft/libft.a

COMMON = parsing/parsing_input.c parsing/stack_utils.c \
         algorithm/operations_utils.c algorithm/sort_utils.c

SRCS = $(COMMON) src/main.c src/bench.c \
       algorithm/operations.c algorithm/operations_2.c \
       algorithm/operations_3.c algorithm/simple.c \
       algorithm/medium.c algorithm/complex.c \
       printf/ft_printf.c printf/ft_printf_utils.c \
       printf/ft_printf_utils_2.c

BONUS_SRCS = $(COMMON) src/checker_bonus.c \
             get_next_line/get_next_line_bonus.c \
             get_next_line/get_next_line_utils_bonus.c

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(CHECKER)

$(CHECKER): $(LIBFT) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(CHECKER)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C libft

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C libft clean

fclean: clean
	$(RM) $(NAME) $(CHECKER)
	$(MAKE) -C libft fclean

re: fclean
	$(MAKE) all

.PHONY: all bonus clean fclean re