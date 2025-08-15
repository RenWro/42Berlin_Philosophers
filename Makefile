# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/02 07:35:11 by rwrobles          #+#    #+#              #
#    Updated: 2025/08/15 22:17:47 by rwrobles         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME    = philo
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -g

SRC_DIR = src
INCLUDES = -Ilib

SRCS = main.c init.c threads.c lifecycle.c helpers.c threads_utils.c
SRC_PATHS = $(addprefix $(SRC_DIR)/, $(SRCS))
OBJS = $(SRC_PATHS:.c=.o)

all: $(NAME)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "✅ Built $(NAME)"

clean:
	@rm -f $(OBJS)
	@echo "🧹 Cleaned object files"

fclean: clean
	@rm -f $(NAME)
	@echo "🗑️ Removed binary"

re: fclean all

valgrind: all
	valgrind --leak-check=full --track-origins=yes ./$(NAME)

.PHONY: all clean fclean re valgrind