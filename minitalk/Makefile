# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/03/28 21:14:20 by gylim             #+#    #+#              #
#    Updated: 2023/05/15 20:51:07 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minitalk
CLIENT = client
SERVER = server
CLIENT_BONUS = client_bonus
SERVER_BONUS = server_bonus

CC = cc
CFLAGS = -Werror -Wall -Wextra

SERVER_SRCS = srcs/server.c
CLIENT_SRCS = srcs/client.c
BONUS_SERVER_SRCS = bonus/server_bonus.c
BONUS_SERVER_OBJS = $(BONUS_SERVER_SRCS:.c=.o)
BONUS_CLIENT_SRCS = bonus/client_bonus.c
BONUS_CLIENT_OBJS = $(BONUS_CLIENT_SRCS:.c=.o)

ifdef BONUS_FLAG
	SERVER_OBJS = $(BONUS_SERVER_OBJS)
	CLIENT_OBJS = $(BONUS_CLIENT_OBJS)
else
	SERVER_OBJS = $(SERVER_SRCS:.c=.o)
	CLIENT_OBJS = $(CLIENT_SRCS:.c=.o)
endif

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

bonus:
	make BONUS_FLAG=1 all

$(NAME): $(SERVER) $(CLIENT)

$(SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

clean: 
	rm -f $(SERVER_OBJS) $(CLIENT_OBJS) $(BONUS_SERVER_OBJS) $(BONUS_CLIENT_OBJS)

fclean:
	make clean
	rm -f $(SERVER) $(CLIENT)

re:
	make fclean
	make all

.PHONY: clean fclean re all bonus
