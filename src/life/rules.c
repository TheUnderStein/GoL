/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rules.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:29 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 15:15:26 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"

/*
** Returns the index before v on an axis of length max, going round to max - 1
** before 0.
*/
static size_t	wrap_prev(size_t v, size_t max)
{
	if (v == 0)
		return (max - 1);
	return (v - 1);
}

/*
** Returns the index after v on an axis of length max, going round to 0 after
** max - 1.
*/
static size_t	wrap_next(size_t v, size_t max)
{
	if (v == max - 1)
		return (0);
	return (v + 1);
}

/*
** Counts the live cells among the 8 around (x, y). The grid wraps, so cells on
** opposite edges are neighbours. Adding the cells works because ALIVE is 1 and
** DEAD is 0.
*/
static int	count_neighbors(t_grid *grid, size_t x, size_t y)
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

/*
** Applies Conway's rules (B3/S23) to a cell c with n live neighbours: a live
** cell with 2 or 3 survives, a dead cell with exactly 3 comes alive, and every
** other cell is dead.
*/
static t_cell	next_state(t_cell c, int n)
{
	if (c == ALIVE && (n == 2 || n == 3))
		return (ALIVE);
	if (c == DEAD && n == 3)
		return (ALIVE);
	return (DEAD);
}

/*
** Computes the next generation of the whole grid into the next array, records
** now as the death time of every cell that dies, then swaps the arrays so the
** new generation becomes the current one.
*/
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
									count_neighbors(grid, x, y));
			if (grid->cells[i] == ALIVE && grid->next[i] == DEAD)
				grid->died_at[i] = now;
			x++;
		}
		y++;
	}
	grid_swap();
}
