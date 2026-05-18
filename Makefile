# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/02/09 12:11:31 by emunoz            #+#    #+#              #
#    Updated: 2025/05/14 16:18:37 by emunoz           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME  	=  so_long

CC 	  	=  cc
CFLAGS 	= -Wall -Wextra -Werror

GAME  	=  so_long.c  					\
		   game/ft_game_utils.c 		\
		   game/ft_get_images.c 		\
		   game/ft_movements.c 			\
		   game/ft_print_game.c			\
		   game/ft_start_game.c			\
		   game/ft_end_game.c			\
		   enemy/ft_enemy_pos.c			\
		   enemy/ft_move_enemy.c		\

ERRORS 	= errors/ft_check_ber.c 		\
		  errors/ft_check_content.c 	\
		  errors/ft_check_errors.c 		\
		  errors/ft_check_exit.c		\
		  errors/ft_check_rectangle.c	\
		  errors/ft_check_walls.c		\
		  errors/ft_check_fits.c		\

UTILS  	= utils/ft_itoa.c 				\
		  utils/ft_read.c 				\
		  utils/ft_split.c 				\
		  utils/ft_strchr.c				\
		  utils/ft_strdup.c				\
		  utils/ft_strjoin.c			\
		  utils/ft_strlen.c				\
		  utils/ft_substr.c				\

RM		= rm -rf

Y = "\033[33m"
R = "\033[31m"
G = "\033[32m"
B = "\033[34m"
X = "\033[0m"
UP = "\033[A"
CUT = "\033[K"

OBJS	= $(GAME:.c=.o) $(ERRORS:.c=.o) $(UTILS:.c=.o)

all:		$(NAME)

%.o: %.c
		@$(CC) $(CFLAGS) -c -o $@ $<
		@printf $(UP)$(CUT)
		@echo $(Y)Compiling [$<]...$(X)

$(NAME): $(OBJS)
				@printf $(UP)$(CUT)		
				@echo $(Y)Compiling [$(NAME)]...$(X)
				@echo $(G)Finished [$(NAME)]$(X)
				@make -C mlx_linux
				@$(CC) $(OBJS) -Lmlx_linux -lmlx_Linux -L/usr/lib -Imlx_linux -lXext -lX11 -lm -lz -o $(NAME)


clean:
	@-make -C mlx_linux clean 2>/dev/null
	@$(RM) $(OBJS)
	@echo $(R)Removed [$(OBJS)]$(X)

fclean:
	@-make -C mlx_linux clean 2>/dev/null
	@$(RM) $(OBJS)
	@$(RM) $(NAME)
	@echo $(R)Removed [$(OBJS)]$(X)
	@echo $(R)Removed [$(NAME)]$(X)

re:			fclean all

.PHONY:		all clean fclean re