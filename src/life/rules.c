/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rules.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:29 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 18:13:30 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"

static size_t	wrap_prev(size_t v, size_t max)
{
	if (v == 0)
		return (max - 1);
	return (v - 1);
}

static size_t	wrap_next(size_t v, size_t max)
{
	if (v == max - 1)
		return (0);
	return (v + 1);
}

static int	count_neihgbors(t_grid *grid, size_t x, size_t y)
{
	t_cell	*c;
	size_t	l;
	size_t	r;
	size_t	u;
	size_t	d;

	c = grid->cells + y * grid->stride;
	l = wrap_prev(x, grid->w);
	r = wrap_next(x, grid->w);
	u = wrap_prev(y, grid->h) * grid->stride;
	d = wrap_next(y, grid->h) * grid->stride;
	return (grid->cells[u + l] + grid->cells[u + x] + grid->cells[u + r]
			+ c[l] + c[r] + grid->cells[d + l]
			+ grid->cells[d + x] + grid->cells[d + r]);
}

static t_cell	next_state(t_cell c, int n)
{
	if (c == ALIVE && (n == 2 || n == 3))
		return (ALIVE);
	if (c == DEAD && n == 3)
		return (ALIVE);
	return (DEAD);
}

void	grid_step(Uint64 now)
{
	t_grid	*grid;
	size_t	x;
	size_t	y;
	size_t	i;

	grid = *grid_self();
	y = 0;
	while (y < grid->h)
	{
		x = 0;
		while (x < grid->w)
		{
			i = y * grid->stride + x;
			grid->next[i] = next_state(grid->cells[i],
									count_neihgbors(grid, x, y));
			if (grid->cells[i] == ALIVE && grid->next[i] == DEAD)
				grid->died_at[i] = now;
			x++;
		}
		y++;
	}
	grid_swap();
}

void	grid_randomize(int size, int density)
{
	t_grid	*grid;
	size_t	x0;
	size_t	y0;
	size_t	x;
	size_t	y;

	grid = *grid_self();
	if (size < 0)
		size = 0;
	if ((size_t)size > grid->w)
		size = grid->w;
	if ((size_t)size > grid->h)
		size = grid->h;
	y0 = (grid->h - size) / 2;
	x0 = (grid->w - size) / 2;
	y = y0;
	while (y < y0 + size)
	{
		x = x0;
		while (x < x0 + size)
		{
			*cell(x, y) = (rand() % 100 < density) * ALIVE;
			x++;
		}
		y++;
	}
}

