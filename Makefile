# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/11 00:47:56 by aregragu          #+#    #+#              #
#    Updated: 2025/04/17 21:59:08 by aregragu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME            = fractol
NAME_BONUS		= fractol_bonus
CC              = cc
CFLAGS          = -Wall -Wextra -Werror
LFLAGS          = -L/usr/include/minilibx-linux -lmlx -lXext -lX11 -lm
RM              = rm -f

# Files
SRC_DIR         = src
SRC_FILES       = main.c init.c render.c sets.c utils.c events.c
SRC             = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS            = $(SRC:.c=.o)

# Bonus
SRC_BONUS_DIR   = src_bonus
SRC_BONUS_FILES = main_bonus.c init_bonus.c render_bonus.c sets_bonus.c utils_bonus.c events_bonus.c
SRC_BONUS       = $(addprefix $(SRC_BONUS_DIR)/, $(SRC_BONUS_FILES))
OBJS_BONUS      = $(SRC_BONUS:.c=.o)

# Rules
all: $(NAME)

$(NAME): src/fract_ol.h $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LFLAGS) -o $(NAME)

bonus: $(NAME_BONUS)

$(NAME_BONUS): src_bonus/fract_ol_bonus.h $(OBJS_BONUS)
	@$(CC) $(CFLAGS) $(OBJS_BONUS) $(LFLAGS) -o $(NAME_BONUS)

clean:
	@$(RM) $(OBJS) $(OBJS_BONUS)

fclean: clean
	@$(RM) $(NAME) $(NAME_BONUS)

re: fclean all

.SECONDARY: $(OBJS) $(OBJS_BONUS)  

.PHONY: all clean fclean re bonus
