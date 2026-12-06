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
** Describes how the current world (Life grid or Lenia) is drawn: its size in
** cells, the size of one cell in pixels, and the screen position of its
** top-left corner, centred in the output and moved by the camera. Lenia cells
** are LENIA_SCALE / CELL_MIN times bigger than Life cells at the same zoom,
** so fully zoomed out both fill the screen.
*/
t_view	get_view(t_event *data, int out_w, int out_h)
{
	t_view	v;

	v.w = (*grid_self())->w;
	v.h = (*grid_self())->h;
	v.cs = data->current_cell_size;
	if (data->lenia)
	{
		v.w = (*lenia_self())->w;
		v.h = (*lenia_self())->h;
		v.cs = data->current_cell_size * LENIA_SCALE / (float)CELL_MIN;
	}
	v.x = SDL_floorf((out_w - v.w * v.cs) / 2
			+ wrap_pos(0, data->cam_x, v.w * v.cs));
	v.y = SDL_floorf((out_h - v.h * v.cs) / 2
			+ wrap_pos(0, data->cam_y, v.h * v.cs));
	return (v);
}

/*
** Converts the window position (mx, my), such as the mouse cursor, into the
** cell of the current world under it, writing it to cx and cy. Uses the same
** view as draw_texture and wraps round the world, so every point of the
** window maps to a cell. Always returns true.
*/
bool	screen_to_cell(t_event *data, float mx, float my, size_t *cx, size_t *cy)
{
	t_view	v;
	int		out_w;
	int		out_h;

	SDL_RenderCoordinatesFromWindow(*get_renderer(), mx, my, &mx, &my);
	SDL_GetCurrentRenderOutputSize(*get_renderer(), &out_w, &out_h);
	v = get_view(data, out_w, out_h);
	*cx = wrap_index(SDL_floorf((mx - v.x) / v.cs), v.w);
	*cy = wrap_index(SDL_floorf((my - v.y) / v.cs), v.h);
	return (true);
}
