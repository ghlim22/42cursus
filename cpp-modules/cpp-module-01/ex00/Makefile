NAME = zombie
CC = c++
CXXFLAGS = -Wall -Wextra -Werror

SRC = main.cpp \
	  newZombie.cpp \
	  randomChump.cpp \
	  Zombie.cpp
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
