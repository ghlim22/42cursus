# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/10/10 15:22:26 by gylim             #+#    #+#              #
#    Updated: 2022/12/22 15:57:01 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS_DIR = srcs
HEADER_DIR = includes

SRCS_LIST_MAND = ft_isalnum.c \
	   		ft_isalpha.c \
	   		ft_isascii.c \
	   		ft_isdigit.c \
	  		ft_isprint.c \
	   		ft_tolower.c \
	   		ft_toupper.c \
	   		ft_bzero.c \
	   		ft_calloc.c \
	   		ft_memchr.c \
	   		ft_memcmp.c \
	   		ft_memcpy.c \
	   		ft_memmove.c \
	   		ft_memset.c \
	   		ft_strchr.c \
	   		ft_strdup.c \
	   		ft_strlcat.c \
	   		ft_strlcpy.c \
	   		ft_strlen.c \
	   		ft_strncmp.c \
	   		ft_strnstr.c \
	   		ft_strrchr.c \
	   		ft_atoi.c \
	   		ft_substr.c \
	   		ft_strjoin.c \
	   		ft_strtrim.c \
	   		ft_split.c \
	   		ft_itoa.c \
	   		ft_strmapi.c \
	   		ft_striteri.c \
	   		ft_putchar_fd.c \
	   		ft_putstr_fd.c \
	   		ft_putendl_fd.c \
	   		ft_putnbr_fd.c\

SRCS_MAND = $(addprefix $(SRCS_DIR)/, $(SRCS_LIST_MAND))

OBJCS_MAND = $(SRCS_MAND:.c=.o)

SRCS_LIST_BONUS = ft_lstnew_bonus.c \
			 ft_lstadd_front_bonus.c \
			 ft_lstsize_bonus.c \
			 ft_lstlast_bonus.c \
			 ft_lstadd_back_bonus.c \
			 ft_lstdelone_bonus.c \
			 ft_lstclear_bonus.c \
			 ft_lstiter_bonus.c \
			 ft_lstmap_bonus.c

SRCS_BONUS = $(addprefix $(SRCS_DIR)/, $(SRCS_LIST_BONUS))

OBJCS_BONUS = $(SRCS_BONUS:.c=.o)

HEADER_LIST_MAND = libft.h

HEADER_MAND = $(addprefix $(HEADER_DIR)/, $(HEADER_LIST_MAND))

HEADER_LIST_BONUS = libft_bonus.h

HEADER_BONUS = $(addprefix $(HEADER_DIR)/, $(HEADER_LIST_BONUS))

ifdef BONUS_FLAG
	OBJCS = $(OBJCS_MAND) $(OBJCS_BONUS)
	HEADER = $(HEADER_MAND) $(HEADER_BONUS)
else
	OBJCS = $(OBJCS_MAND)
	HEADER = $(HEADER_MAND)
endif

all: $(NAME)

bonus:
	make BONUS_FLAG=1 all

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -I $(HEADER_DIR) -c $< -o $@

$(NAME): $(OBJCS)
	ar rcs $@ $^

clean: 
	rm -f $(OBJCS_MAND) $(OBJCS_BONUS)

fclean: clean
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: clean fclean re all bonus
