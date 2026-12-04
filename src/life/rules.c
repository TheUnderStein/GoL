/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rules.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:29 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 18:55:21 by adeville         ###   ########.fr       */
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
	return (grid->cells[u + l].value + grid->cells[u + x].value + grid->cells[u + r].value
			+ c[l].value + c[r].value + grid->cells[d + l].value
			+ grid->cells[d + x].value + grid->cells[d + r].value);
}

/*
** Applies Conway's rules (B3/S23) to a cell c with n live neighbours: a live
** cell with 2 or 3 survives, a dead cell with exactly 3 comes alive, and every
** other cell is dead.
*/
static bool	next_state(t_cell c, int n)
{
	if (c.value == ALIVE && (n == 2 || n == 3))
		return (ALIVE);
	if (c.value == DEAD && n == 3)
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
			if (next_state(grid->cells[i],count_neighbors(grid, x, y)))
			{
				grid->next[i].value = ALIVE;
				if (!grid->cells[i].value){
					int color = count_neighbors_color(grid, x, y);
					if (color + 10 > color)
						color += 10;
					else
						color = 255;
					grid->next[i].color = color;
				}
				else
				{
					if ( grid->cells[i].color > 1)
						grid->next[i].color = grid->cells[i].color - 1;
					else
						grid->next[i].color = 0;
				}
			}
			else {
				grid->next[i].value = DEAD;
			}
			if (grid->cells[i].value == ALIVE && grid->next[i].value == DEAD)
			{
				grid->died_at[i] = now;
				grid->next[i].color = 0;	
			}
				
			x++;
		}
		y++;
	}
	grid_swap();
}
