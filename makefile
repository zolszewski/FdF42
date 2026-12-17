# ---------------------------------------------------------------------------- #
#                                  VARIABLES                                   #
# ---------------------------------------------------------------------------- #

NAME			:=	fdf

# --------------------------------- PATHNAMES -------------------------------- #

SRC				+=	0_main.c
SRC				+=	0_parsing.c
SRC				+=	0_init_parsing.c
SRC				+=	0_init_space.c
SRC				+=	0_get_size_map.c
SRC				+=	0_build_window.c
SRC				+=	0_init.c
SRC				+=	1_input.c
SRC				+=	2_update_position.c
SRC				+=	2_moves_utils.c
SRC				+=	3_draw.c
SRC				+=	3_draw_utils.c
SRC				+=	3_draw_iso.c

# --------------------------------- COMMANDS --------------------------------- #

CC				:=	cc
RM				:=	/bin/rm -rf
MKDIR			:=	mkdir -p
CLONE			:=	git clone
CD				:=	cd

# ----------------------------------- PATHS ---------------------------------- #

INCLUDES		:=	src/

SRCS_DIR		:=	src/
SRCS			:=	$(addprefix $(SRCS_DIR), $(SRC))

OBJS_DIR		:=	obj/
OBJS			:=	$(addprefix $(OBJS_DIR), $(SRC:.c=.o))

DEPS			:=	$(OBJS:.o=.d)

MLX_DIR			:=	minilibx-linux/

MLX_REPO		:=	https://github.com/42Paris/minilibx-linux.git

# ----------------------------------- FLAGS -------	--------------------------- #

CFLAGS			+=	-Wall
CFLAGS			+=	-Wextra
CFLAGS			+=	-Werror
CFLAGS			+=	-MMD
CFLAGS			+=	-MP
CFLAGS			+=	-O3
CFLAGS			+=	-Ofast

#DEBUG_CFLAGS	+=	-fsanitize=address,undefined
DEBUG_CFLAGS	+=	-g3

MLX_LIB			+=	-Iusr/include
MLX_LIB			+=	-I$(MLX_DIR)

MLX_FLAGS		+=	-lXrandr
MLX_FLAGS		+=	-lXinerama
MLX_FLAGS		+=	-lXfixes
MLX_FLAGS		+=	-lXi
MLX_FLAGS		+=	-lbsd
MLX_FLAGS		+=	-lXrender
MLX_FLAGS		+=	-lXdmcp
MLX_FLAGS		+=	-Iminilibx-linux -lmlx_Linux
MLX_FLAGS		+=	-L$(MLX_DIR)
MLX_FLAGS		+=	-L/usr/lib
MLX_FLAGS		+=	-Imlx_Linux
MLX_FLAGS		+=	-lXext
MLX_FLAGS		+=	-lX11
MLX_FLAGS		+=	-lm
MLX_FLAGS		+=	-lz

MAKE_NO_PRINT	:=	--no-print-directory
MAKE_FLAGS		+=	$(MAKE_NO_PRINT)
MAKE_FLAGS		+=	-C

# ---------------------------------------------------------------------------- #
#                                    RULES                                     #
# ---------------------------------------------------------------------------- #

$(OBJS_DIR)%.o:		$(SRCS_DIR)%.c
					$(MKDIR) $(dir $@)
					$(CC) $(CFLAGS) -I $(INCLUDES) $(MLX_LIB) -c $< -o $@

all:				$(NAME)

$(MLX_DIR):
					$(CLONE) $(MLX_REPO)
					$(MAKE) $(MAKE_FLAGS) $(MLX_DIR)

$(NAME):			$(MLX_DIR) $(OBJS)
					$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(MLX_FLAGS)

clean:
					$(RM) $(OBJS_DIR)
					$(RM) $(MLX_DIR)

fclean:				clean
					$(RM) $(NAME)

re:					fclean all

bonus:				all

debug:
					$(MAKE) $(MAKE_NO_PRINT) CFLAGS+="$(DEBUG_CFLAGS)" re

-include			$(DEPS)

.PHONY:				all clean fclean re bonus debug
