/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:08:26 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 00:19:40 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H


# define CELL_MIN		2
# define CELL_MAX		50
# define STEP_MS 		1
# define FADE_MS 		1000
# define STEP_MS 		10
# define FADE_MS 		1500
# define FADE_START		0.4f
# define GAP_MIN		5

# include "error.h"
# include "parser.h"
# include "event.h"

typedef enum e_render_type {
	WINDOW,
	RENDERER,
} t_render_type;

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

t_error		render_cells(t_event *data, Uint64 now);
bool		screen_to_cell(t_event *data, float mx, float my,
			size_t *cx, size_t *cy);
void		render_cleanup(void);
t_error		SDL_init(t_data *data);
t_error		texture_init(size_t w, size_t h);
t_error		set_background(void);

#endif
