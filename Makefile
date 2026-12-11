NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Werror -Wextra 

SRC =  ft_puthex.c ft_printf.c ft_putchar.c ft_putnbr.c ft_putstr.c ft_unsigned_n.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re