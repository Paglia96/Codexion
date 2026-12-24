CC = cc
CFLAGS = -Wall -Wextra -Werror
TFLAG = -pthread # -fsanitize=address,leak -g
NAME = codexion

SRCS = codexion.c arg_parser.c hub_initializer.c
OBJS := $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(TFLAG) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(TFLAG) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean fclean all re
