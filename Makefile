NAME		= gollpaper

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -O2

# ---- Sources -------------------------------------------------------------- #
# Add new files here (e.g. src/grid.c)
SRCS		= \
				main.c \
				src/arena/arena_alloc.c \
				src/arena/arena_cleanup.c \
				src/life/grid.c \
				src/life/grid_edit.c \
				src/life/rules.c \
				src/life/randomize.c \
				src/parser/parser.c \
				src/lenia/kernel.c \
				src/lenia/lenia.c \
				src/lenia/step.c \
				src/lenia/lenia_pattern.c \
				src/lenia/lenia_render.c \
				src/pattern/pattern.c \
				src/pattern/rle_load.c \
				src/pattern/rle_save.c \
				src/render/context.c \
				src/render/window.c \
				src/render/colour.c \
				src/render/texture.c \
				src/render/draw.c \
				src/render/camera.c \
				src/input/clipboard.c \
				src/input/shortcuts.c \
				src/input/events.c \
				src/input/keyboard.c \
				src/input/mouse.c \
				src/world/world.c \
				src/menu/menu.c \
				src/menu/menu_rows.c \
				src/menu/menu_apply.c \

OBJ_DIR		= obj
OBJS		= $(SRCS:%.c=$(OBJ_DIR)/%.o)
DEPS		= $(OBJS:.o=.d)

# ---- SDL3 (built locally into dependencies/) ------------------------------ #
DEP_DIR		= dependencies
SDL_SRC		= $(DEP_DIR)/SDL
SDL_BUILD	= $(SDL_SRC)/build
SDL_PREFIX	= $(CURDIR)/$(DEP_DIR)/sdl3-install
SDL_LIB		= $(SDL_PREFIX)/lib/libSDL3.so
SDL_REPO	= https://github.com/libsdl-org/SDL.git

INCLUDES	= -Iinclude -Isrc/arena -I$(SDL_PREFIX)/include
LDFLAGS		= -L$(SDL_PREFIX)/lib -Wl,-rpath,$(SDL_PREFIX)/lib
LDLIBS		= -lSDL3

# ---- Icon (macOS only) ---------------------------------------------------- #
# Finder custom icon for the executable. It lives in the file's extended
# attributes, so it has to be put back after every link.
ICON		= GoL.png
UNAME		:= $(shell uname)
ifeq ($(UNAME), Darwin)
SET_ICON	= osascript -l JavaScript -e 'ObjC.import("AppKit"); \
	$$.NSWorkspace.sharedWorkspace.setIconForFileOptions( \
	$$.NSImage.alloc.initWithContentsOfFile("$(CURDIR)/$(ICON)"), \
	"$(CURDIR)/$(NAME)", 0)' > /dev/null
else
SET_ICON	= true
endif

# ---- Rules ---------------------------------------------------------------- #
all: $(NAME)

$(NAME): $(SDL_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@
	@$(SET_ICON)
	@rm -rf $(OBJ_DIR)

$(OBJ_DIR)/%.o: %.c | $(SDL_LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

# Clones SDL if missing, then builds and installs it locally (only once)
$(SDL_LIB):
	@if [ ! -f $(SDL_SRC)/CMakeLists.txt ]; then \
		git clone --depth 1 $(SDL_REPO) $(SDL_SRC); \
	fi
	cmake -S $(SDL_SRC) -B $(SDL_BUILD) -DCMAKE_BUILD_TYPE=Release \
		-DCMAKE_INSTALL_PREFIX=$(SDL_PREFIX) -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF
	cmake --build $(SDL_BUILD) -j$$(nproc)
	cmake --install $(SDL_BUILD)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

# Removes the SDL build too (next `make` rebuilds it, takes a while)
distclean: fclean
	rm -rf $(SDL_BUILD) $(SDL_PREFIX)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean distclean re
