NAME    = armv4t-emulator

CC      = cc
CFLAGS  = -Wall -Wextra -std=c99 -g #-Werror

AS      = arm-none-eabi-as
OBJCOPY = arm-none-eabi-objcopy

SRC     = src/main.c \
          src/cpu.c \
          src/memory.c

OBJ     = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

test: $(NAME)
	$(AS) -o test/test.o test/test.s
	$(OBJCOPY) -O binary test/test.o test/test.bin
	./$(NAME) test/test.bin

clean:
	rm -f $(OBJ) test/test.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re test
