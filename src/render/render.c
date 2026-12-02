/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:21:19 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 22:37:02 by adeville         ###   ########.fr       */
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

t_error	set_background(void)
{
	if (!SDL_SetRenderDrawColor(*get_renderer(), 0, 0, 0, 255)
								|| !SDL_RenderClear(*get_renderer()))
		return (render_error);
	return (no_error);
}

t_error	render_cells(Uint32 *colour)
{
	t_grid			*grid;
	SDL_Renderer	*ren;
	SDL_FRect		r;
	size_t			x;
	size_t			y;
	int				v;
	t_cell			c;
	int				out_w;
	int				out_h;

	grid = *grid_self();
	ren =  *get_renderer();
	SDL_GetCurrentRenderOutputSize(ren, &out_w, &out_h);
	y = 0;
	while (y < grid->h)
	{
		x = 0;
		while (x < grid->w)
		{
			c = *cell(x, y);
			if(c != DEAD)
			{
				r = (SDL_FRect){
					(out_w - (float)grid->w * CELL) / 2 + x * CELL,
					(out_h - (float)grid->h * CELL) / 2 + y * CELL,
					CELL - 1,
					CELL - 1
				};
				if (c == ALIVE)
					v = 255;
				else
					v = c * 100 / ALIVE;
				SDL_SetRenderDrawColor(ren, RED(*colour) * v / 255,  GREEN(*colour) * v / 255,  BLUE(*colour) * v / 255, 255);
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