# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/16 22:23:56 by mabuqare          #+#    #+#              #
#    Updated: 2025/12/04 13:31:30 by mabuqare         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = fractol

CC = cc
CFLAGS = -Wall -Wextra -Werror -O3
MLXFLAGS = -Lminilibx-linux -lmlx -lXext -lX11


MLX_DIR = minilibx-linux
MLX_LIB = $(MLX_DIR)/libmlx.a

SRCS = main.c \
       parse_input.c \
       math_utils.c \
       render.c \
       render_utils.c \
       str_utils.c \
       num_utils.c \
       events.c

BONUS_SRCS = main_bonus.c \
             parse_input_bonus.c \
             render_bonus.c \
             render_utils.c \
             math_utils.c \
             str_utils.c \
             num_utils.c \
             events.c

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(MLX_LIB) $(NAME)

$(MLX_LIB):
	@make -C $(MLX_DIR) --silent

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLXFLAGS) -o $(NAME)

bonus: $(MLX_LIB) .bonus

.bonus: $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(MLXFLAGS) -o $(NAME)
	@touch .bonus

clean:
	rm -f $(OBJS) $(BONUS_OBJS) .bonus
	@make -C $(MLX_DIR) clean --silent

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus