NAME = harlFilter
CC = c++
CXXFLAGS = -Wall -Wextra -Werror

SRC = main.cpp \
	  Harl.cpp
OBJ = $(SRC:.cpp=.o)
%.o: %.cpp
	$(CC) $(CXXFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CXXFLAGS) $^ -o $@

.PHONY: test
test:
	make all
	./$(NAME) main.cpp "std" "42seoul"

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
