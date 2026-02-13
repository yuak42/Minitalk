NAME_SERVER = server
NAME_CLIENT = client

SRC_SERVER = server.c
SRC_CLIENT = client.c

OBJ_SERVER = $(SRC_SERVER:.c=.o)
OBJ_CLIENT = $(SRC_CLIENT:.c=.o)

CFLAGS = -Wall -Werror -Wextra
CC = cc

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

BONUS_NAME_SERVER = server_bonus
BONUS_NAME_CLIENT = client_bonus

BONUS_SRC_SERVER = server_bonus.c
BONUS_SRC_CLIENT = client_bonus.c

BONUS_OBJ_SERVER = $(BONUS_SRC_SERVER:.c=.o)
BONUS_OBJ_CLIENT = $(BONUS_SRC_CLIENT:.c=.o)


all: $(LIBFT) $(NAME_SERVER) $(NAME_CLIENT)

$(NAME_SERVER): $(OBJ_SERVER)
	$(CC) $(CFLAGS) $(OBJ_SERVER) $(LIBFT) -o $(NAME_SERVER)

$(NAME_CLIENT): $(OBJ_CLIENT)
	$(CC) $(CFLAGS) $(OBJ_CLIENT) $(LIBFT) -o $(NAME_CLIENT)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

clean:
	rm -f $(OBJ_SERVER) $(OBJ_CLIENT) $(BONUS_OBJ_SERVER) $(BONUS_OBJ_CLIENT)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME_SERVER) $(NAME_CLIENT) $(BONUS_NAME_SERVER) $(BONUS_NAME_CLIENT)
	make -C $(LIBFT_DIR) fclean

re: fclean all

bonus: $(LIBFT) $(BONUS_OBJ_SERVER) $(BONUS_OBJ_CLIENT)
	$(CC) $(CFLAGS) $(BONUS_OBJ_SERVER) $(LIBFT) -o $(BONUS_NAME_SERVER)
	$(CC) $(CFLAGS) $(BONUS_OBJ_CLIENT) $(LIBFT) -o $(BONUS_NAME_CLIENT)

.PHONY: all clean fclean re bonus

