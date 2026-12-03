/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:31 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 01:02:17 by adeville         ###   ########.fr       */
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
	return (&grid->cells[y * grid->stride + x]);
}

t_error	grid_init(size_t w, size_t h)
{
	t_grid	*grid;
	
	grid = gc_alloc(sizeof(*grid));
	if (!grid)
		return (alloc_error);

	grid->cells = gc_alloc(w * h);
	grid->next = gc_alloc(w * h);
	grid->died_at = gc_alloc(w * h * sizeof(*grid->died_at));

	if (!grid->cells || !grid->next || !grid->died_at)
		return (alloc_error);
	grid->stride = w;
	grid->max_h = h;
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

void	grid_resize(size_t w, size_t h)
{
	t_grid	*grid;

	grid = *grid_self();
	if (w > grid->stride)
		w = grid->stride;

	if (h > grid->max_h)
		h = grid->max_h;

	grid->w = w;
	grid->h = h;
}

void	grid_clear(void)
{
	t_grid *grid;

	grid = *grid_self();
	memset(grid->cells, 0, grid->stride * grid->max_h);
	memset(grid->died_at, 0,
		grid->stride * grid->max_h * sizeof(*grid->died_at));
}

/*
** Flips the cell at (x, y). A killed cell fades out like a natural death,
** a revived one shows at full brightness straight away.
*/
void	toggle_cell(size_t x, size_t y, Uint64 now)
{
	t_grid	*grid;
	size_t	i;

	grid = *grid_self();
	if (x >= grid->w || y >= grid->h)
		return ;
	i = y * grid->stride + x;
	if (grid->cells[i] == ALIVE)
	{
		grid->cells[i] = DEAD;
		grid->died_at[i] = now;
	}
	else
		grid->cells[i] = ALIVE;
}

/*
** Forces the cell at (x, y) to state. Only a cell that was alive starts
** fading, so erasing over dead cells doesn't restart their fade.
*/
void	set_cell(size_t x, size_t y, t_cell state, Uint64 now)
{
	t_grid	*grid;
	size_t	i;

	grid = *grid_self();
	if (x >= grid->w || y >= grid->h)
		return ;
	i = y * grid->stride + x;
	if (state == DEAD && grid->cells[i] == ALIVE)
		grid->died_at[i] = now;
	grid->cells[i] = state;
}
