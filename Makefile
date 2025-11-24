# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/01 14:02:21 by sohamdan          #+#    #+#              #
#    Updated: 2025/11/19 00:51:46 by mbouyi           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# This is the brain of the whole operation.
# Let's get this ship going!

# ──────────────────────────────────────────────────────────────────────────────
# COLOURS
# ──────────────────────────────────────────────────────────────────────────────

BLACK        = \033[0;30m
RED          = \033[0;31m
GREEN        = \033[0;32m
YELLOW       = \033[0;33m
BLUE         = \033[0;34m
MAGENTA      = \033[0;35m
CYAN         = \033[0;36m
WHITE        = \033[0;37m

BOLD_BLACK   = \033[1;30m
BOLD_RED     = \033[1;31m
BOLD_GREEN   = \033[1;32m
BOLD_YELLOW  = \033[1;33m
BOLD_BLUE    = \033[1;34m
BOLD_MAGENTA = \033[1;35m
BOLD_CYAN    = \033[1;36m
BOLD_WHITE   = \033[1;37m

RESET        = \033[0m

# ──────────────────────────────────────────────────────────────────────────────
# COMPILER SETTINGS
# ──────────────────────────────────────────────────────────────────────────────

CC			= cc

CFLAGS      = -Wall -Wextra -Werror -g -I $(MINILIB) -I $(LIBFT)

CFLAGS_MAIN = $(CFLAGS) -I $(INCLUDES_DIR)

LIB_FLAGS	= -L$(MINILIB) -lmlx_Linux -lXext -lX11 -L$(LIBFT) -lft -lm
# LIB_FLAGS	= -L$(MINILIB) -lmlx -framework OpenGL -framework AppKit -L$(LIBFT) -lft -lm

RM			= rm -rf

# ──────────────────────────────────────────────────────────────────────────────
# DIRECTORIES
# ──────────────────────────────────────────────────────────────────────────────

LIBFT			= ./libft

MINILIB			= /usr/include/minilibx-linux/
# MINILIB		= ./minilibx_opengl_20191021

MATH_DIR		= math

PARSING_DIR		= parsing

RAYTRACER_DIR	= raytracer

UTILS_DIR		= utils

INCLUDES_DIR	= includes

OBJ_DIR			= obj

# ──────────────────────────────────────────────────────────────────────────────
# FILE LISTS
# ──────────────────────────────────────────────────────────────────────────────

NAME			= minirt

INCLUDES_SRCS	= minirt.h

MATH_SRCS		= vec_ops1.c vec_ops2.c color_ops.c

PARSING_SRCS	= parser.c error.c helper.c parser_utils.c

RAYTRACER_SRCS	= camera.c rays.c intersections.c intersect_sphere.c \
				  intersect_cylinder.c intersect_plane.c render.c lighting.c

UTILS_SRCS		= intersect_cylinder_util.c mlx_management.c ft_atof.c ft_malloc.c \
				  ft_split_gc.c ft_strtrim_gc.c

HEADER_FILE		= $(addprefix $(INCLUDES_DIR)/, $(INCLUDES_SRCS))

SRCS			= main.c \
				  $(addprefix $(MATH_DIR)/, $(MATH_SRCS)) \
				  $(addprefix $(PARSING_DIR)/, $(PARSING_SRCS)) \
				  $(addprefix $(RAYTRACER_DIR)/, $(RAYTRACER_SRCS)) \
				  $(addprefix $(UTILS_DIR)/, $(UTILS_SRCS))

OBJECTS			= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# ──────────────────────────────────────────────────────────────────────────────
# BONUS
# ──────────────────────────────────────────────────────────────────────────────

CFLAGS_BONUS			= $(CFLAGS) -I $(BONUS_DIR)/$(INCLUDES_DIR)

BONUS_DIR				= bonus

NAME_BONUS				= minirt_bonus

INCLUDES_SRCS_BONUS		= minirt_bonus.h

MATH_SRCS_BONUS			= vec_ops1_bonus.c vec_ops2_bonus.c color_ops_bonus.c

PARSING_SRCS_BONUS		= parser_bonus.c error_bonus.c helper_bonus.c \
						  parser_utils_bonus.c parse_light_bonus.c

RAYTRACER_SRCS_BONUS	= camera_bonus.c rays_bonus.c intersections_bonus.c \
						  intersect_sphere_bonus.c intersect_cylinder_bonus.c \
						  intersect_plane_bonus.c render_bonus.c lighting_bonus.c

UTILS_SRCS_BONUS		= intersect_cylinder_util_bonus.c mlx_management_bonus.c \
						  ft_atof_bonus.c ft_malloc_bonus.c  ft_split_gc_bonus.c ft_strtrim_gc_bonus.c

HEADER_FILE_BONUS		= $(addprefix $(BONUS_DIR)/$(INCLUDES_DIR)/, $(INCLUDES_SRCS_BONUS))

SRCS_BONUS				= $(BONUS_DIR)/main_bonus.c \
						  $(addprefix $(BONUS_DIR)/$(MATH_DIR)/, $(MATH_SRCS_BONUS)) \
						  $(addprefix $(BONUS_DIR)/$(PARSING_DIR)/, $(PARSING_SRCS_BONUS)) \
						  $(addprefix $(BONUS_DIR)/$(RAYTRACER_DIR)/, $(RAYTRACER_SRCS_BONUS)) \
						  $(addprefix $(BONUS_DIR)/$(UTILS_DIR)/, $(UTILS_SRCS_BONUS))

OBJECTS_BONUS			= $(addprefix $(OBJ_DIR)/, $(SRCS_BONUS:.c=.o))

# ──────────────────────────────────────────────────────────────────────────────
# TARGETS
# ──────────────────────────────────────────────────────────────────────────────

.PHONY: all clean fclean re bonus

all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(OBJECTS) $(LIBFT)/libft.a
	@$(CC) -o $(NAME) $(OBJECTS) $(LIB_FLAGS)
	@echo "$(BOLD_GREEN)Executable ready!$(RESET)"

$(NAME_BONUS): $(OBJECTS_BONUS) $(LIBFT)/libft.a
	@$(CC) -o $(NAME_BONUS) $(OBJECTS_BONUS) $(LIB_FLAGS)
	@echo "$(BOLD_GREEN)Bonus executable ready!$(RESET)"

$(OBJ_DIR)/%.o: %.c $(HEADER_FILE)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS_MAIN) -c $< -o $@
	@echo "$(CYAN)Compiling $<$(RESET)"

$(OBJ_DIR)/$(BONUS_DIR)/%.o: $(BONUS_DIR)/%.c $(HEADER_FILE_BONUS)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS_BONUS) -c $< -o $@
	@echo "$(CYAN)Compiling $<$(RESET)"

$(LIBFT)/libft.a:
	@$(MAKE) --no-print-directory -C $(LIBFT)

clean:
	@echo "$(BOLD_RED)Cleaning object files…$(RESET)"
	@$(RM) $(OBJ_DIR)
	@$(MAKE) --no-print-directory clean -C $(LIBFT)

fclean: clean
	@echo "$(BOLD_RED)Cleaning executables…$(RESET)"
	@$(RM) $(NAME) $(NAME_BONUS)
	@$(MAKE) --no-print-directory fclean -C $(LIBFT)

re: fclean all