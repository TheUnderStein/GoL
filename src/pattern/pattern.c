/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 19:23:11 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"


/*
** Returns true if a cell of a line of the grid is alive. The line starts at
** index start and has count cells, step apart: step 1 for a row, stride for a
** column.
*/
static bool line_alive(t_grid *grid, size_t start, size_t step, size_t count)
{
	while (count--)
	{
		if (grid->cells[start] == ALIVE)
			return (true);
		start += step;
	}
	return (false);
}

/*
** Finds the smallest rectangle holding every live cell, by scanning in from
** each edge until a row or column with a live cell is found. Writes it to out
** and returns true, or returns false if the grid is empty. The box doesn't
** wrap: a pattern crossing an edge gets a box as wide or tall as the grid.
*/
static bool live_bounds(t_grid *grid, t_area *out)
{
	size_t  end_x;
	size_t  end_y;

	out->y = 0;
	while (out->y < grid->h
			&& !line_alive(grid, out->y * grid->stride, 1, grid->w))
		out->y++;
	if (out->y == grid->h)
		return (false);
	end_y = grid->h;
	while (!line_alive(grid, (end_y -1) * grid->stride, 1, grid->w))
		end_y--;
	out->x = 0;
	while (!line_alive(grid, out->x, grid->stride, grid->h))
		out->x++;
	end_x = grid->w;
	while (!line_alive(grid, end_x -1, grid->stride, grid->h))
		end_x--;
	out->w = end_x - out->x;
	out->h = end_y - out->y;
	return (true);
}

/*
** Copies the rectangle area of the grid into out: sets its size and allocates
** its cells in arena id, so the caller decides how long they live (until the
** next copy for the clipboard, until the file is written for a save).
** Coordinates wrap around the grid, so the rectangle can cross an edge.
** Returns argument_error for an empty rectangle and alloc_error if the
** allocation fails.
*/
t_error pattern_from_area(t_arena id, t_area area, t_pattern *out)
{
	t_grid  *grid;
	size_t  gx;
	size_t  gy;
	size_t  i;

	if (!area.w || !area.h)
		return (argument_error);
	grid = *grid_self();
	out->w = area.w;
	out->h = area.h;
	out->cells = arena_alloc(id, area.w * area.h * sizeof(t_cell));
	if (!out->cells)
		return (alloc_error);
	i = 0;
	while (i < area.w * area.h)
	{
		gx = (area.x + i % area.w) % grid->w;
		gy = (area.y + i / area.w) % grid->h;
		out->cells[i] = grid->cells[gy * grid->stride + gx];
		i++;
	}
	return (no_error);
}

/*
** Copies the smallest rectangle holding every live cell into out, ready to be
** saved. Its cells are allocated in arena id. Returns not_found_error if the
** grid has no live cell, alloc_error if the allocation fails.
*/
t_error pattern_from_live(t_arena id, t_pattern *out)
{
	t_area  area;

	if (!live_bounds(*grid_self(), &area))
		return (not_found_error);
	return (pattern_from_area(id, area, out));
}

/*
** Writes pattern p into the grid with its top-left corner at (x, y), replacing
** the cells under it, dead ones included. Coordinates wrap around the grid, so
** the pattern can cross an edge. Cells it kills start fading like a natural
** death.
*/
void    pattern_stamp(t_pattern *p, size_t x, size_t y)
{
	t_grid  *grid;
	Uint64  now;
	size_t  i;

	grid = *grid_self();
	now = SDL_GetTicks();
	i = 0;
	while (i < p->w * p->h)
	{
		set_cell((x + i % p->w) % grid->w, (y + i / p->w) % grid->h,
				p->cells[i], now);
		i++;
	}
}