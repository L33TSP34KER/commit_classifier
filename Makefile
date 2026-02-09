##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## project makefile
##

SRC = ./src/main.cpp \
	./src/Parser.cpp \
	./src/tokenizer.cpp \
	./src/Model.cpp

OBJ = $(SRC:.c=.o)
OBJ := $(OBJ:.cpp=.o)

CFLAGS   = -Wall -Wextra -Werror -pedantic -march=native 
CXXFLAGS = -Wall -Wextra -Werror -pedantic -march=native -std=c++20 
LDFLAGS  = 
NAME = commit

CC = clang++


all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(NAME)

re: clean all

.PHONY: all clean re
