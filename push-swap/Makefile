# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/10/10 15:22:26 by gylim             #+#    #+#              #
#    Updated: 2023/06/27 11:14:51 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
BONUS_NAME = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC_DIR = src
SRC_FILES = deque.c \
			deque2.c \
			deque3.c \
			deque_backend.c \
			input.c \
			input_check.c \
			input_split.c \
			input_split_utils.c \
			input_split_utils2.c \
			sort.c \
			sort_atob.c \
			sort_base.c \
			sort_base_utils.c \
			sort_btoa.c \
			sort_insts.c \
			sort_insts2.c \
			sort_insts3.c \
			sort_rearrange.c \
			sort_utils.c \
			sort_utils2.c \
			stack_push.c \
			stack_reverse_rotate.c \
			stack_rotate.c \
			stack_swap.c \
			main.c \
			utils.c
BONUS_SRC_DIR = bonus_src
BONUS_SRC_FILES = deque_bonus.c \
				  deque2_bonus.c \
				  deque3_bonus.c \
			      deque_backend_bonus.c \
				  input_bonus.c \
				  input_check_bonus.c \
				  input_split_bonus.c \
				  input_split_utils_bonus.c \
				  input_split_utils2_bonus.c \
				  sort_bonus.c \
				  sort_insts_bonus.c \
				  sort_utils_bonus.c \
				  sort_utils2_bonus.c \
			 	  sort_utils3_bonus.c \
				  stack_push_bonus.c \
				  stack_reverse_rotate_bonus.c \
				  stack_rotate_bonus.c \
				  stack_swap_bonus.c \
				  main_bonus.c \
				  utils_bonus.c
ifdef BONUS_FLAG
	NAME = $(BONUS_NAME)
	SRC_DIR = $(BONUS_SRC_DIR)
	SRC_FILES = $(BONUS_SRC_FILES)
endif
SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))

OBJ_DIR = obj
OBJ_FILES = $(SRC_FILES:.c=.o)
OBJS = $(addprefix $(OBJ_DIR)/, $(OBJ_FILES))

all: $(NAME)

bonus:
	make BONUS_FLAG=1 all

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): | $(OBJ_DIR)

$(OBJ_DIR):
	mkdir $(OBJ_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean: 
	rm -rf $(OBJ_DIR)

fclean:
	rm -rf $(OBJ_DIR)
	rm -f $(NAME) $(BONUS_NAME)

re:
	make fclean
	make all

.PHONY: clean fclean re all bonus