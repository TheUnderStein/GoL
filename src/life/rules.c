/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rules.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:29 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 17:48:43 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"

static int	is_alive(size_t x, size_t y)
{
	t_grid	*grid;

	grid = *grid_self();
	if (x >= grid->w || y >= grid->h)
		return (0);
	return (*cell(x, y));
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

static t_cell	next_state(t_cell alive, int n)
{
	if (alive)
		return (n == 2 || n == 3);
	return (n == 3);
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
			grid->next[y * grid->w + x] = next_state(*cell(x, y),
									count_neihgbors(x, y));
			x++;
		}
		y++;
	}
	grid_swap();
}