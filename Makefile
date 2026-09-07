NAME = miniRT

CC = cc
CFLAGS = -Wall -Werror -Wextra -g
LIBFLAGS = -lm -lXext -lX11

SRC_DIR = src

BUILD_DIR = build
LIBFT_A = libft/libft.a
LIBMLX_A = minilibx-linux/libmlx.a

VPATH = $(SRC_DIR)

SRC = main.c
include $(SRC_DIR)/raytracer/export.mk
include $(SRC_DIR)/mlx_win/export.mk
include $(SRC_DIR)/parser/export.mk
include $(SRC_DIR)/render/export.mk
include $(SRC_DIR)/utils/export.mk
include $(SRC_DIR)/math/export.mk

OBJ = $(addprefix $(BUILD_DIR)/,$(SRC:.c=.o))

all: $(NAME)

$(LIBFT_A):
	@make -C libft

$(LIBMLX_A):
	@make -C minilibx-linux

$(BUILD_DIR):
	@mkdir -p $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@$(CC) $(CFLAGS) -c $^ -o $@

$(NAME): $(OBJ) $(LIBFT_A) $(LIBMLX_A)
	@$(CC) $(CFLAGS) $(LIBFLAGS) $(OBJ) $(LIBFT_A) $(LIBMLX_A) -o $(NAME)

clean:
	@rm -rf $(OBJ)
	@make clean -C minilibx-linux
	@make fclean -C libft

fclean: clean
	@rm -rf $(NAME)

re: fclean all
