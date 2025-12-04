# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/16 22:23:56 by mabuqare          #+#    #+#              #
#    Updated: 2025/12/04 15:18:07 by mabuqare         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = fractol

CC = cc
CFLAGS = -Wall -Wextra -Werror -O3
MLXFLAGS = -lmlx -lXext -lX11 -lm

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

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLXFLAGS) -o $(NAME)

bonus: .bonus

.bonus: $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(MLXFLAGS) -o $(NAME)
	@touch .bonus

clean:
	rm -f $(OBJS) $(BONUS_OBJS) .bonus

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus