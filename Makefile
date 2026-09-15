NAME		= miniRT

CC			= cc
<<<<<<< HEAD
CFLAGS		= -Wall -Wextra -Werror -g -O3
=======
CFLAGS		= -Wall -Wextra -Werror -O
>>>>>>> optimization_mo
RM			= rm -rf
MAKEFLAGS	+= --no-print-directory

LIBFLAGS	= -lm -lXext -lX11

MLX_DIR		= minilibx-linux
MLX_REPO	= https://github.com/42paris/minilibx-linux.git
MLX			= $(MLX_DIR)/libmlx.a

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRC_DIR		= src
OBJ_DIR		= obj
INC_DIR		= include

INCLUDES	= -I$(INC_DIR) \
			  -I$(LIBFT_DIR) \
			  -I$(MLX_DIR)

VPATH		= $(SRC_DIR)

SRC			= main.c

include $(SRC_DIR)/raytracer/export.mk
include $(SRC_DIR)/mlx_win/export.mk
include $(SRC_DIR)/parser/export.mk
include $(SRC_DIR)/render/export.mk
include $(SRC_DIR)/utils/export.mk
include $(SRC_DIR)/math/export.mk

OBJ			= $(addprefix $(OBJ_DIR)/,$(SRC:.c=.o))

# Colors

RESET		= \033[0m
BOLD		= \033[1m
RED			= \033[31m
GREEN		= \033[32m
YELLOW		= \033[33m
BLUE		= \033[34m
CYAN		= \033[36m

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT) $(MLX)
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) $(LIBFLAGS) -o $(NAME)
	@printf "$(GREEN)$(BOLD)[OK]$(RESET) $(CYAN)%s$(RESET) created successfully\n" "$(NAME)"

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@printf "$(BLUE)[CC]$(RESET) $(YELLOW)%s$(RESET) has been compiled\n" "$(@F:.o=)"

$(LIBFT):
	@printf "$(BLUE)[MAKE]$(RESET) Building libft...\n"
	@$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	@if [ ! -d "$(MLX_DIR)" ]; then \
		printf "$(BLUE)[GIT]$(RESET) Cloning MiniLibX...\n"; \
		git clone $(MLX_REPO) $(MLX_DIR); \
	fi
	@printf "$(BLUE)[MAKE]$(RESET) Building MiniLibX...\n"
	@$(MAKE) -C $(MLX_DIR)

clean:
	@$(RM) $(OBJ_DIR)
	@printf "$(YELLOW)[CLEAN]$(RESET) object directory removed\n"
	@$(MAKE) -C $(LIBFT_DIR) clean
	@if [ -d "$(MLX_DIR)" ]; then \
		$(MAKE) -C $(MLX_DIR) clean; \
	fi

fclean: clean
	@$(RM) $(NAME)
	@printf "$(RED)[FCLEAN]$(RESET) $(NAME) removed\n"
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@$(RM) $(MLX_DIR)
	@printf "$(RED)[FCLEAN]$(RESET) MiniLibX removed\n"

re: fclean all

.PHONY: all clean fclean re
