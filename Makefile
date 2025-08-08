# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/07/25 16:50:43 by axbaudri          #+#    #+#              #
#    Updated: 2024/12/13 14:06:14 by axbaudri         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc

CFLAGS = -Wall -Wextra -Werror -g

RM = rm -f

NAME = pipex

SRCS = check_argv.c \
	free_pipe.c \
	init_pipe.c \
	pipex.c \
	read_content.c

OBJS = $(SRCS:.c=.o)

LIBFT = libft/libft.a

$(NAME): $(OBJS) $(LIBFT)
	$(CC) -g $(CFLAGS) $(OBJS) libft/libft.a -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C libft/

all: $(NAME)

clean:
	$(RM) $(OBJS)

re: fclean $(NAME)

fclean: clean
	$(RM) $(NAME)
	make clean -C libft/

.PHONY: all clean re fclean
