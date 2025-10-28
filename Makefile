#This is the Captin speaking!
#Let's get this ship going!

# ──────────────────────────────────────────────────────────────────────────────
# COLOURS
# ──────────────────────────────────────────────────────────────────────────────

BLACK        = \\033[0;30m
RED          = \\033[0;31m
GREEN        = \\033[0;32m
YELLOW       = \\033[0;33m
BLUE         = \\033[0;34m
MAGENTA      = \\033[0;35m
CYAN         = \\033[0;36m
WHITE        = \\033[0;37m

BOLD_BLACK   = \\033[1;30m
BOLD_RED     = \\033[1;31m
BOLD_GREEN   = \\033[1;32m
BOLD_YELLOW  = \\033[1;33m
BOLD_BLUE    = \\033[1;34m
BOLD_MAGENTA = \\033[1;35m
BOLD_CYAN    = \\033[1;36m
BOLD_WHITE   = \\033[1;37m

RESET        = \\033[0m

# ──────────────────────────────────────────────────────────────────────────────
# COMPILER SETTINGS
# ──────────────────────────────────────────────────────────────────────────────

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I $(MINILIB) -I $(LIBFT) -I ./includes -g
LIB_FLAGS	= -L$(MINILIB) -lmlx_Linux -lXext -lX11 -L$(LIBFT) -lft -lm
#LIB_FLAGS	= -L$(MINILIB) -lmlx -framework OpenGL -framework AppKit -L$(LIBFT) -lft -lm
RM			= rm -rf

# ──────────────────────────────────────────────────────────────────────────────
# DIRECTORIES
# ──────────────────────────────────────────────────────────────────────────────

LIBFT			= ./libft

MINILIB			= /usr/include/minilibx-linux/
#MINILIB		= ./minilibx_opengl_20191021

MATH_DIR		= math

PARSING_DIR		= parsing

RAYTRACER_DIR	= raytracer

UTILS_DIR		= utils

OBJ_DIR			= obj

# ──────────────────────────────────────────────────────────────────────────────
# FILE LISTS
# ──────────────────────────────────────────────────────────────────────────────

NAME			= minirt

MATH_SRCS		= vec_ops1.c vec_ops2.c color_ops.c

PARSING_SRCS	= parser.c

RAYTRACER_SRCS	= camera.c rays.c intersections.c intersect_sphere.c \
				  intersect_cylinder.c intersect_plane.c render.c lighting.c

UTILS_SRCS		= intersect_cylinder_util.c mlx_management.c ft_atof.c test_print.c ft_malloc.c

SRCS			= main.c \
				$(addprefix $(MATH_DIR)/, $(MATH_SRCS)) \
				$(addprefix $(PARSING_DIR)/, $(PARSING_SRCS)) \
				$(addprefix $(RAYTRACER_DIR)/, $(RAYTRACER_SRCS)) \
				$(addprefix $(UTILS_DIR)/, $(UTILS_SRCS))

OBJECTS			= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# ──────────────────────────────────────────────────────────────────────────────
# TARGETS
# ──────────────────────────────────────────────────────────────────────────────

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJECTS) $(LIBFT)/libft.a
	@$(CC) -o $(NAME) $(OBJECTS) $(LIB_FLAGS)
	@echo "$(BOLD_GREEN)Executable ready!$(RESET)"

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(CYAN)Compiling $<!$(RESET)"

$(LIBFT)/libft.a:
	@$(MAKE) --no-print-directory -C $(LIBFT)

clean:
	@$(MAKE) --no-print-directory fclean -C $(LIBFT)
	@echo "$(BOLD_RED)Cleaning object files…$(RESET)"
	@$(RM) $(OBJ_DIR)

fclean: clean
	@echo "$(BOLD_RED)Cleaning executable…$(RESET)"
	@$(RM) $(NAME)

re: fclean all