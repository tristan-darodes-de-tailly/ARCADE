##
## EPITECH PROJECT, 2024
## Arcade
## File description:
## Makefile
##

CC        =   g++

CPPFLAGS  +=  -W -Wall -Wextra -std=c++20 -Isrc -lm -fPIC -fno-gnu-unique
LDFLAGS   =   -ldl

## Executable principal
NAME      =   arcade
SRC       =   src/main.cpp src/Arcade.cpp src/Menu.cpp
OBJ       =   $(SRC:.cpp=.o)

## Compilations spécifiques pour les bibliothèques dynamiques
LIBS      =   $(NAME_SDL2) $(NAME_SFML) $(NAME_NCURSES) $(NAME_SNAKE) $(NAME_NIBBLER)
LDFLAGS_SO=   -shared 
SFML_FLAGS=		-lsfml-graphics -lsfml-window -lsfml-system
NCURSES_FLAGS= -lncurses 
SDL2_FLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf

## Noms des bibliothèques dynamiques
NAME_SDL2 =   lib/arcade_sdl2.so
NAME_SFML =   lib/arcade_sfml.so
NAME_NCURSES= lib/arcade_ncurses.so
NAME_SNAKE = lib/arcade_snake.so
NAME_NIBBLER = lib/arcade_nibbler.so

## Source pour chaque bibliothèque
SRC_SDL2  =   src/SDL2.cpp
SRC_SFML  =   src/SFML.cpp
SRC_NCURSES= src/ncurses.cpp
SRC_SNAKE = src/Snake.cpp
SRC_NIBBLER = src/Nibbler.cpp

## Objets pour chaque bibliothèque (pas nécessairement requis mais inclus pour cohérence)
OBJ_SDL2  =   $(SRC_SDL2:.cpp=.o)
OBJ_SFML  =   $(SRC_SFML:.cpp=.o)
OBJ_NCURSES= $(SRC_NCURSES:.cpp=.o)
OBJ_SNAKE = $(SRC_SNAKE:.cpp=.o)
OBJ_NIBBLER = $(SRC_NIBBLER:.cpp=.o)

all:            core games graphicals

core:           $(NAME)

$(NAME):        $(OBJ)
				$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

## Cibles pour les bibliothèques dynamiques
games:          $(NAME_SNAKE) $(NAME_NIBBLER)

graphicals:     $(NAME_SFML) $(NAME_SDL2) $(NAME_NCURSES)

$(NAME_SNAKE):   $(SRC_SNAKE)
				$(CC) $(CPPFLAGS) $(LDFLAGS_SO) -o $@ $^

$(NAME_NIBBLER):   $(SRC_NIBBLER)
				$(CC) $(CPPFLAGS) $(LDFLAGS_SO) -o $@ $^

$(NAME_SDL2):   $(SRC_SDL2)
				$(CC) $(CPPFLAGS) $(LDFLAGS_SO) -o $@ $^ $(SDL2_FLAGS)

$(NAME_SFML):   $(SRC_SFML)
				$(CC) $(CPPFLAGS) $(LDFLAGS_SO) -o $@ $^ $(SFML_FLAGS)

$(NAME_NCURSES):$(SRC_NCURSES)
				$(CC) $(CPPFLAGS) $(LDFLAGS_SO) -o $@ $^ $(NCURSES_FLAGS)

clean:
	$(RM) $(OBJ) $(OBJ_MENU) $(OBJ_SDL2) $(OBJ_SFML) $(OBJ_NCURSES) $(OBJ_SNAKE) $(OBJ_NIBBLER)

fclean: clean
		$(RM) $(NAME) $(LIBS)

re: fclean all

.PHONY: clean fclean re all games graphicals
