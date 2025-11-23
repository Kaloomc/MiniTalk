# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/23 13:13:30 by fgarnier          #+#    #+#              #
#    Updated: 2025/11/23 13:13:55 by fgarnier         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME_CLIENT = client
NAME_SERVER = server

CC      = gcc
CFLAGS  = -Wall -Wextra -Werror

LIBFT_DIR   = libft
LIBFT_A     = $(LIBFT_DIR)/libft.a

PRINTF_DIR  = ft_printf
PRINTF_SRCS = ft_printf.c nbr_utils.c str_utils.c
PRINTF_OBJS = $(addprefix $(PRINTF_DIR)/, $(PRINTF_SRCS:.c=.o))

CLIENT_SRC  = client.c
SERVER_SRC  = server.c

CLIENT_OBJ  = $(CLIENT_SRC:.c=.o)
SERVER_OBJ  = $(SERVER_SRC:.c=.o)

all: $(LIBFT_A) $(NAME_CLIENT) $(NAME_SERVER)

# Build client
$(NAME_CLIENT): $(CLIENT_OBJ) $(LIBFT_A) $(PRINTF_OBJS)
	$(CC) $(CFLAGS) $(CLIENT_OBJ) $(PRINTF_OBJS) $(LIBFT_A) -o $(NAME_CLIENT)

# Build server
$(NAME_SERVER): $(SERVER_OBJ) $(LIBFT_A) $(PRINTF_OBJS)
	$(CC) $(CFLAGS) $(SERVER_OBJ) $(PRINTF_OBJS) $(LIBFT_A) -o $(NAME_SERVER)

# Build libft
$(LIBFT_A):
	make -C $(LIBFT_DIR)

# Compile ft_printf objects
$(PRINTF_DIR)/%.o: $(PRINTF_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean objects
clean:
	rm -f $(CLIENT_OBJ) $(SERVER_OBJ) $(PRINTF_OBJS)
	make -C $(LIBFT_DIR) clean

# Full clean
fclean: clean
	rm -f $(NAME_CLIENT) $(NAME_SERVER)
	make -C $(LIBFT_DIR) fclean

# Rebuild
re: fclean all

.PHONY: all clean fclean re
