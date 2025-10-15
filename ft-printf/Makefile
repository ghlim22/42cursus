# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/12/19 13:48:46 by gylim             #+#    #+#              #
#    Updated: 2023/01/09 14:35:42 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS_DIR = srcs
HEADER_DIR = includes

SRCS_LIST_MAND = ft_printf.c\
				 ft_write.c\
				 print_addr.c\
				 print_char.c\
				 print_hex.c\
				 print_nbr.c\
				 print_str.c\
				 print_uint.c
				 

SRCS_MAND = $(addprefix $(SRCS_DIR)/, $(SRCS_LIST_MAND))

OBJCS_MAND = $(SRCS_MAND:.c=.o)
	
HEADER_LIST_MAND = ft_printf.h

HEADER_MAND = $(addprefix $(HEADER_DIR)/, $(HEADER_LIST_MAND))

OBJCS = $(OBJCS_MAND)
HEADER = $(HEADER_MAND)

all : $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -I $(HEADER_DIR) -c $< -o $@

$(NAME): $(OBJCS)
	make -C ./libft all
	cp ./libft/libft.a ./$(NAME)
	ar rcs $@ $^

clean:
	make -C ./libft clean
	rm -f $(OBJCS_MAND) $(OBJCS_BONUS)

fclean: clean
	rm -f ./libft/libft.a
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: clean fclean re all bonus
