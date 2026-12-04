/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 12:00:00 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** Moves pos by cam along one axis and wraps the result into [0, size), so the
** camera can pan forever over the wrapping grid.
*/
float	wrap_pos(float pos, float cam, float size)
{
	pos = SDL_fmodf(pos + cam, size);
	if (pos < 0)
		pos += size;
	return (pos);
}

/*
** Wraps the index v into [0, n), negative values included: for example -1
** becomes n - 1.
*/
static size_t	wrap_index(float v, size_t n)
{
	long	i;

	i = (long)v % (long)n;
	if (i < 0)
		i += n;
	return ((size_t)i);
}

/*
** Converts the window position (mx, my), such as the mouse cursor, into the
** grid cell under it, writing it to cx and cy. Uses the same origin as
** draw_texture and wraps round the grid, so every point of the window maps to a
** cell. Always returns true.
*/
bool	screen_to_cell(t_event *data, float mx, float my, size_t *cx, size_t *cy)
{
	t_grid	*grid;
	int		out_w;
	int		out_h;
	float	ox;
	float	oy;

	grid = *grid_self();
	SDL_RenderCoordinatesFromWindow(*get_renderer(), mx, my, &mx, &my);
	SDL_GetCurrentRenderOutputSize(*get_renderer(), &out_w, &out_h);
	ox = SDL_floorf((out_w - (float)grid->w * data->current_cell_size) / 2
			+ wrap_pos(0, data->cam_x,
				(float)grid->w * data->current_cell_size));
	oy = SDL_floorf((out_h - (float)grid->h * data->current_cell_size) / 2
			+ wrap_pos(0, data->cam_y,
				(float)grid->h * data->current_cell_size));
	*cx = wrap_index(SDL_floorf((mx - ox) / data->current_cell_size), grid->w);
	*cy = wrap_index(SDL_floorf((my - oy) / data->current_cell_size), grid->h);
	return (true);
}
