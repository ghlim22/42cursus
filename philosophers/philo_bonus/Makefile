# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/08/20 16:03:52 by gylim             #+#    #+#              #
#    Updated: 2023/10/12 15:55:39 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo_bonus
CC = cc
CFLAGS = -Wall -Wextra -Werror

LIB = -lpthread
SRC = argv_bonus.c \
	  data_bonus.c \
	  eat_bonus.c \
	  main_bonus.c \
	  monitor_bonus.c \
	  routine_bonus.c \
	  run_bonus.c \
	  utils_bonus.c
OBJ = $(SRC:.c=.o)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

all: $(NAME)

bonus:
	make all

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(LIB) -o $@ $^

clean:
	rm -f $(OBJ)

fclean:
	make clean
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: clean fclean re all bonus
