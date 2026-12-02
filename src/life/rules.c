/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rules.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:29 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 21:39:52 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"

static int	is_alive(size_t x, size_t y)
{
	t_grid	*grid;

	grid = *grid_self();
	if (x >= grid->w || y >= grid->h)
		return (0);
	return (*cell(x, y) == ALIVE);
}

static int	count_neihgbors(size_t x, size_t y)
{
	int	n;
	int	dx;
	int	dy;

	n = 0;
	dy = -1;
	while (dy <= 1)
	{
		dx = -1;
		while (dx <= 1)
		{
			if (dx || dy)
				n += is_alive(x + dx, y + dy);
			dx++;
		}
		dy++;
	}
	return (n);
}

static t_cell	next_state(t_cell c, int n)
{
	if (c == ALIVE && (n == 2 || n == 3))
		return (ALIVE);
	if (c < ALIVE && n == 3)
		return (ALIVE);
	if (c > 0)
		return (c - 1);
	return (DEAD);
}

void	grid_step(void)
{
	t_grid	*grid;
	size_t	x;
	size_t	y;

	grid = *grid_self();
	y = 0;
	while (y < grid->h)
	{
		x = 0;
		while (x < grid->w)
		{
			grid->next[y * grid->stride + x] = next_state(*cell(x, y),
									count_neihgbors(x, y));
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

