/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:21:19 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 13:41:05 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dependencies.h"
#include "parser.h"
#include "render.h"
#include "error.h"
#include "life.h"
#include "gc.h"


static SDL_Window	**get_window(void)
{
	static SDL_Window	*window = NULL;

	return (&window);
}

static SDL_Renderer	**get_renderer(void)
{
	static SDL_Renderer	*renderer = NULL;

	return (&renderer);
}

t_error	SDL_init(t_data *data)
{
	SDL_DisplayID			id;
	const SDL_DisplayMode	*mode;
	
	SDL_SetHint(SDL_HINT_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR, "0");
	if (!SDL_Init(SDL_INIT_VIDEO))
		return (init_error);

	id = SDL_GetPrimaryDisplay();
	mode = SDL_GetDesktopDisplayMode(id);
	if (!mode)
		return (init_error);
	data->width = mode->w;
	data->height = mode->h;
	if (!SDL_CreateWindowAndRenderer(
		"Game of Life", (data->width * data->ratio), (data->height * data->ratio),
		SDL_WINDOW_RESIZABLE, get_window(), get_renderer()))
		return (SDL_Log("%s", SDL_GetError()), init_error);
	SDL_SetRenderVSync(*get_renderer(), 1);
	return (no_error);
}

static Uint32	hue_to_rgb(int h)
{
	int	x;

	x = (h % 60) * 255 / 60;
	if (h < 60)
		return (255 << 16 | x << 8);
	if (h < 120)
		return ((255 - x) << 16 | 255 << 8);
	if (h < 180)
		return (255 << 8 | x);
	if (h < 240)
		return ((255 - x) << 8 | 255);
	if (h < 300)
		return (x << 16 | 255);
	return (255 << 16 | (255 - x));
}

/*
** Position of a cell along one axis, moved by the camera and wrapped
** around the grid's size in pixels, since the grid has no edges.
*/
static float	wrap_pos(float pos, float cam, float size)
{
	pos = SDL_fmodf(pos + cam, size);
	if (pos < 0)
		pos += size;
	return (pos);
}

t_error	set_background(void)
{
	if (!SDL_SetRenderDrawColor(*get_renderer(), 0, 0, 0, 255)
								|| !SDL_RenderClear(*get_renderer()))
		return (render_error);
	return (no_error);
}


t_error	render_cells(t_event *data, Uint64 now)
{
	t_grid			*grid;
	SDL_Renderer	*ren;
	SDL_FRect		r;
	Uint32			col;
	size_t			x;
	size_t			y;
	size_t			i;
	int				out_w;
	int				out_h;
	float			b;

	grid = *grid_self();
	ren =  *get_renderer();
	SDL_GetCurrentRenderOutputSize(ren, &out_w, &out_h);
	y = 0;
	while (y < grid->h)
	{
		x = 0;
		while (x < grid->w)
		{
			i = y *grid->stride + x;
			if (grid->cells[i] == ALIVE)
				b = 1.0f;
			else if (grid->died_at[i])
				b = FADE_START * (1 - (now - grid->died_at[i]) / (float)FADE_MS);
			else
				b = 0;
			if (b > 0)
			{
				r = (SDL_FRect){
					(out_w - (float)grid->w * data->current_cell_size) / 2 + wrap_pos(x * data->current_cell_size,
						data->cam_x, (float)grid->w * data->current_cell_size),
					(out_h - (float)grid->h * data->current_cell_size) / 2 + wrap_pos(y * data->current_cell_size,
						data->cam_y, (float)grid->h * data->current_cell_size),
					data->current_cell_size - 1,
					data->current_cell_size - 1
				};
				col = data->colour;
				if (col == PAL_RAINBOW)
					col = hue_to_rgb((now / RAINBOW_SPEED
						+ x * 360 * RAINBOW_CYCLES / grid->w
						+ y * RAINBOW_CYCLES / grid->h) % 360);
				SDL_SetRenderDrawColor(ren, RED(col) * b,
					GREEN(col) * b,BLUE(col) * b, 255);
				SDL_RenderFillRect(ren, &r);
			}
			x++;
		}
		y++;
	}
	SDL_RenderPresent(ren);
	return (no_error);
}

void	render_cleanup(void)
{
	if (*get_renderer())
		SDL_DestroyRenderer(*get_renderer());
	if (*get_window())
		SDL_DestroyWindow(*get_window());
	*get_renderer() = NULL;
	*get_window() = NULL;
	SDL_Quit();
}