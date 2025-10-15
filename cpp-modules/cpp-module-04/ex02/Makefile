# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/11/04 13:50:00 by gylim             #+#    #+#              #
#    Updated: 2023/11/19 16:57:35 by gylim            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ex02
CC = c++
CXXFLAGS = -Wall -Wextra -Werror

SRC = main.cpp \
      Animal.cpp \
	  Brain.cpp \
	  Cat.cpp \
	  Dog.cpp \
	  WrongAnimal.cpp \
	  WrongCat.cpp
	
OBJ = $(SRC:.cpp=.o)
%.o: %.cpp
	$(CC) $(CXXFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CXXFLAGS) $^ -o $@

.PHONY: clean
clean:
	rm -f $(OBJ)

.PHONY: fclean
fclean:
	make clean
	rm -f $(NAME)

.PHONY: re
re:
	make fclean
	make all
