NAME = miniRT

CC = cc
CFLAGS = -Wall -Werror -Wextra -g

# TODO: add libmlx stuff
 
SRC_DIR = src

BUILD_DIR = build
LIBFT_A = libft/libft.a

VPATH = $(SRC_DIR)

# Temporary till Mo's libft is used
VPATH += get_next_line

SRC = main.c
include $(SRC_DIR)/parser/export.mk
include $(SRC_DIR)/utils/export.mk

# Temporary till Mo's libft is used
SRC += get_next_line.c get_next_line_utils.c

OBJ = $(addprefix $(BUILD_DIR)/,$(SRC:.c=.o))

all: $(NAME)

$(LIBFT_A):
	@make -C libft

$(BUILD_DIR):
	@mkdir -p $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@$(CC) $(CFLAGS) -c $^ -o $@

$(NAME): $(OBJ) $(LIBFT_A)
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT_A) -o $(NAME)
