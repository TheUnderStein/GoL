/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:08:26 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 18:16:43 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H


# define CELL_MIN		2
# define CELL_MAX		50
# define STEP_MS 		75
# define FADE_MS 		1500
# define FADE_START		0.4f
# define GAP_MIN		5
# define GAP_GREY		40

# include "error.h"
# include "parser.h"
# include "event.h"
# include "life.h"
# include "lenia.h"

typedef enum e_render_type {
	WINDOW,
	RENDERER,
} t_render_type;

typedef struct s_view {
	size_t	w;
	size_t	h;
	float	cs;
	float	x;
	float	y;
}	t_view;

typedef struct s_pixels {
	void	*pixels;
	int		pitch;
	Uint32	*row;
}	t_pixels;

# define CLEAR_HOME		"\033[2J\033[H"
# define COLOR_ALIVE	"\033[34m"
# define COLOR_DEAD		"\033[37m"
# define COLOR_RESET	"\033[0m"
# define COLOR_LEN		5
# define CELL_CHAR		"██"
# define CELL_LEN		6
# define CELL_COLS		2

# define PAL_WHITE		0xFFFFFF
# define PAL_BLACK		0x000000
# define PAL_RED		0xE63946
# define PAL_ORANGE		0xF4A261
# define PAL_YELLOW		0xF9C74F
# define PAL_GREEN		0x43AA8B
# define PAL_CYAN		0x4CC9F0
# define PAL_BLUE		0x4361EE
# define PAL_PURPLE		0x7209B7
# define PAL_PINK		0xF72585
# define PAL_RAINBOW	0x1000000
# define RAINBOW_SPEED	10
# define RAINBOW_CYCLES 2

# define ALPHA(c)			(((c) >> 24) & 0xFF)
# define RED(c)			(((c) >> 16) & 0xFF)
# define GREEN(c)		(((c) >> 8) & 0xFF)
# define BLUE(c)		((c) & 0xFF)

/* Address of the pointer to the SDL window. */
SDL_Window		**get_window(void);

/* Address of the pointer to the SDL renderer. */
SDL_Renderer	**get_renderer(void);

/* Address of the pointer to the texture of the cells. */
SDL_Texture		**get_texture(void);

/* Destroys the texture, renderer and window, quits SDL. */
void			render_cleanup(void);

/* Opens the window and renderer; stores the screen size. */
t_error			SDL_init(t_data *data);

/* Creates the w x h texture, one pixel per cell. */
t_error			texture_init(size_t w, size_t h);

/* Creates the Lenia world and its smooth texture, seeds the first soup. */
t_error			lenia_setup(t_data *cfg);

/* Fully saturated colour for a hue in degrees (0 to 359), as 0xRRGGBB. */
Uint32			hue_to_rgb(int h);

/* Rainbow colour of cell (x, y) at time now. */
Uint32			rainbow(t_grid *grid, size_t x, size_t y, Uint64 now);

/* Brightness of cell i, from 0 to 1, fading after death. */
float			cell_brightness(t_grid *grid, size_t i, Uint64 now);

/* Pixel of colour col at brightness b (0 to 1). */
Uint32			shade(Uint32 col, float b);

/* Draws one Lenia frame at the camera's position and zoom. */
t_error			lenia_render(t_event *data);

/* Draws and shows one frame of the grid. */
t_error			render_cells(t_event *data, Uint64 now);

/* Clears the frame to grey. */
t_error			set_background(void);

/* Draws the wrapping world at the camera's position and zoom. */
void			draw_texture(t_event *data, int out_w, int out_h);

/* pos moved by cam, wrapped into [0, size). */
float			wrap_pos(float pos, float cam, float size);

/* Size (cells), cell size (pixels) and screen origin of the current world. */
t_view			get_view(t_event *data, int out_w, int out_h);

/* Grid cell under a window position; always true. */
bool			screen_to_cell(t_event *data, float mx, float my,
					size_t *cx, size_t *cy);

#endif
