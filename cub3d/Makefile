# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/27 11:12:36 by gylim             #+#    #+#              #
#    Updated: 2024/01/10 20:09:20 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
HEADER = -I./libft/includes -I./mlx -I./src
LIBFT = -L./libft -lft
MLX = -L./mlx -lmlx -framework OpenGL -framework AppKit -lz 

SRCDIR = src

MANDFILE =	args/args_checker.c \
			cub/cub_data.c \
			map/map_checker.c \
			map/map_configurator.c \
			map/map_parser.c \
			map/mc_get_size.c \
			map/mc_tchecker.c \
			map/mc_utils.c \
			map/mcf_checker.c \
			map/mcf_cinfo.c \
			map/mcf_data.c \
			map/mcf_utils.c \
			main.c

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
