# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yanli <yanli@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/18 21:24:30 by yanli             #+#    #+#              #
#    Updated: 2025/09/01 09:11:36 by yanli            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= miniRT

CC			= cc

CFLAGS		= -Wall -Wextra -Werror

LDFLAGS		= -lm -lXext -lX11 -lbsd 

SRCS = src/main.c \
		src/core/init.c \
		src/core/clean.c \
		src/core/error.c \
		src/core/hook.c \
		src/core/sanitizer.c \
		src/render/app.c \
		src/render/cam.c \
		src/render/image.c \
		src/render/render.c \
		src/render/render2.c \
		src/render/render3.c \
		src/render/hit.c \
		src/render/hit2.c \
		src/render/hit3.c \
		src/render/op.c \
		src/render/op2.c \
		src/parsing/map_parser.c \
		src/parsing/map_parser2.c \
		src/parsing/map_parser3.c \
		src/parsing/map_parser4.c \
		src/parsing/map_parser5.c \
		src/parsing/map_parser6.c \
		src/parsing/map_parser7.c \
		src/parsing/map_parser8.c \
		src/parsing/map_parser9.c \
		src/parsing/map_parser10.c \
		src/parsing/map_parser11.c \
		src/parsing/map_parser12.c \
		src/utils/utils.c \
		src/utils/utils2.c


LIBFT_DIR	= lib/libft

LIBFT		= $(LIBFT_DIR)/libft.a

LIBMLX_DIR	= lib/minilibx-linux

LIBMLX		= $(LIBMLX_DIR)/libmlx.a

OBJ_DIR     = obj

OBJS		= $(SRCS:src/%.c=$(OBJ_DIR)/%.o)

INC_DIR		= include $(LIBFT_DIR) $(LIBMLX_DIR)

INC_DIR_FLAGS	= $(addprefix -I,$(INC_DIR))

DEPS		= $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(LIBMLX)
	$(CC) $(OBJS) $(LIBFT) $(LIBMLX) $(LDFLAGS) $(INC_DIR_FLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_DIR_FLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/core/%.o: src/core/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_DIR_FLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/render/%.o: src/render/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_DIR_FLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/parsing/%.o: src/parsing/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_DIR_FLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/utils/%.o: src/utils/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC_DIR_FLAGS) -MMD -MP -c $< -o $@


-include $(DEPS)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(LIBMLX):
	$(MAKE) -C $(LIBMLX_DIR)

clean:
	rm -f $(DEPS) $(OBJS)
	$(MAKE) clean -C $(LIBFT_DIR)
	-$(MAKE) clean -C $(LIBMLX_DIR)
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all re clean fclean
