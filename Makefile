NAME = so_long

FILES =	main \
		utils/moves \
		utils/exit \
		utils/arg_check \
		fill_data/fill_data \
		fill_data/count_map_elements \
		fill_data/number_of_ \
		fill_data/fill_map \
		map_check/map_check \
		map_check/is_exit_reachable \
		map_check/is_collectable_reachable \

SRC_DIR = src
OBJ_DIR = .obj
INC_DIR = include

LIB_DIR = Libft
LIB = $(LIB_DIR)/Libft

MLX_DIR = mlx
MLX = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -Lmlx -lmlx -L/usr/lib/X11 -lXext -lX11
MLX_INCLUDES = -I/opt/X11/include -Imlx

SRCS = $(addprefix $(SRC_DIR)/, $(FILES:%=%.$(FILE_SUFFIX)))
OBJS = $(addprefix $(OBJ_DIR)/, $(FILES:%=%.o))

FILE_SUFFIX = c
COMPILER = cc
FLAGS = -Wall -Wextra -Werror -g -I$(INC_DIR)
RM = rm -rf

all: $(NAME)

$(NAME): $(OBJ_DIR) $(OBJS) $(LIB) $(MLX)
	@echo "Compiling..."
	@$(COMPILER) $(FLAGS) $(OBJS) $(LIB) $(MLX) $(MLX_FLAGS) -o $(NAME)
	@echo "Compilation successful"

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.$(FILE_SUFFIX) | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	@$(COMPILER) $(FLAGS) -c $< -o $@ $(MLX_INCLUDES)
	
$(LIB):
	@$(MAKE) -C $(LIB_DIR)
	
$(MLX):
	@$(MAKE) -C $(MLX_DIR)

clean:
	@echo "Cleaning"
	@$(RM) $(OBJS)
	@$(RM) $(OBJ_DIR)
	@$(MAKE) -C $(LIB_DIR) clean
	@$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIB_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
