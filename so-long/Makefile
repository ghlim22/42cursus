# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/27 11:12:36 by gylim             #+#    #+#              #
#    Updated: 2023/06/19 14:14:44 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long
CC = gcc
CFLAGS = -Wall -Wextra -Werror
HEADER = -I./libft/include -I./mlx
LIBFT = -L./libft -lft
MLX = -L./mlx -lmlx -framework OpenGL -framework AppKit -lz 

SRCDIR = src

MANDFILE =	exit.c \
			main.c \
			map_build.c \
			map_check.c \
			map_check2.c \
			map_open.c \
			move.c \
			render.c \
			utils.c
	
MANDSRC = $(addprefix $(SRCDIR)/, $(MANDFILE))

MANDOBJ = $(MANDSRC:.c=.o)

OBJ = $(MANDOBJ)

%.o: %.c
	$(CC) $(CFLAGS) $(HEADER) -c $< -o $@

all: $(NAME)
.PHONY: all

$(NAME): $(OBJ)
	make -C ./mlx all
	make -C ./libft all
	$(CC) $(CFLAGS) $(LIBFT) $(MLX) $^ -o $(NAME)

clean:
	make -C ./mlx clean
	make -C ./libft clean
	rm -f $(OBJ)
.PHONY: clean

fclean: clean
	make -C ./libft fclean
	rm -f $(OBJ) $(NAME)
.PHONY: fclean

re:
	make fclean
	make all
.PHONY: re
