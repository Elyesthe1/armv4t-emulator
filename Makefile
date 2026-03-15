NAME    = armv4t-emulator

CC      = cc
CFLAGS  = -Wall -Wextra -std=c99 -g #-Werror

SRC     = src/main.c \
          src/cpu.c \
          src/memory.c

OBJ     = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re