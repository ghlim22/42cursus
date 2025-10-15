NAME = ircserv 
CC = c++
#CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -pedantic
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g3

SRCDIR = src
SRCFILES = main.cpp \
      Server.cpp \
	  Utils.cpp \
	  Client.cpp \
	  MsgHandler.cpp \
	  Channel.cpp
SRC = $(addprefix $(SRCDIR)/, $(SRCFILES))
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