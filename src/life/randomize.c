/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   randomize.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 18:01:59 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"

/*
** Limits the requested side of the random square to between 0 and the grid's
** smaller dimension.
*/
static size_t	clamp_side(t_grid *grid, int size)
{
	size_t	side;

	if (size < 0)
		return (0);
	side = size;
	if (side > grid->w)
		side = grid->w;
	if (side > grid->h)
		side = grid->h;
	return (side);
}

/*
** Fills a size x size square in the middle of the grid at random: each cell has
** a density% chance of being alive. Cells outside the square are left as they
** are. size is reduced to fit the grid.
*/
void	grid_randomize(int size, int density)
{
	t_grid	*grid;
	size_t	side;
	size_t	x0;
	size_t	y0;
	size_t	i;

	grid = *grid_self();
	side = clamp_side(grid, size);
	x0 = (grid->w - side) / 2;
	y0 = (grid->h - side) / 2;
	i = 0;
	while (i < side * side)
	{
		(*cell(x0 + i % side, y0 + i / side)).value = (rand() % 100 < density) * ALIVE;
		i++;
	}
}
