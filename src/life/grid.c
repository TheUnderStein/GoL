/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:31 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 17:49:11 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"
#include "gc.h"


t_grid **grid_self(void)
{
	static t_grid	*grid = NULL;

	return (&grid);
}

t_cell *cell(size_t x, size_t y)
{
	t_grid	*grid;

	grid = *grid_self();
	return (&grid->cells[y * grid->w + x]);
}

t_error	grid_init(size_t w, size_t h)
{
	t_grid	*grid;
	
	grid = gc_alloc(sizeof(*grid));
	if (!grid)
		return (alloc_error);

	grid->cells = gc_alloc(w * h);
	grid->next = gc_alloc(w * h);

	if (!grid->cells || !grid->next)
		return (alloc_error);

	grid->w = w;
	grid->h = h;
	*grid_self() = grid;	

	return (no_error);
}

void	grid_swap(void)
{
	t_grid	*grid;
	t_cell	*tmp;

	grid = *grid_self();
	tmp = grid->cells;
	grid->cells = grid->next;
	grid->next = tmp;
}

void	grid_clear(void)
{
	t_grid *grid;

	grid = *grid_self();
	memset(grid->cells, 0, grid->w * grid->h);
}