/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 13:38:32 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"
#include "arena.h"


/*
** Holds the program's single grid. Returns the address of the pointer to it, so
** grid_init can set it and every other function can read it.
*/
t_grid **grid_self(void)
{
	static t_grid	*grid = NULL;

	return (&grid);
}

/*
** Returns a pointer to the cell at (x, y) in the current generation. There is
** no bounds check: x and y must be inside the grid.
*/
t_cell *cell(size_t x, size_t y)
{
	t_grid	*grid;

	grid = *grid_self();
	return (&grid->cells[y * grid->stride + x]);
}

/*
** Allocates the w x h grid and its three arrays: the current generation, the
** next one, and the time each cell died (for the fade). Every cell starts dead.
** Stores the rule as two bitmasks: bit n of birth set means a dead cell with n
** live neighbours comes alive, bit n of survive that a live one stays alive.
** Returns alloc_error if an allocation fails.
*/
t_error	grid_init(size_t w, size_t h, Uint16 birth, Uint16 survive)
{
	t_grid	*grid;
	
	grid = arena_alloc(ARENA_PERM, sizeof(*grid));
	if (!grid)
		return (alloc_error);

	grid->cells = arena_alloc(ARENA_PERM, w * h);
	grid->next = arena_alloc(ARENA_PERM, w * h);
	grid->died_at = arena_alloc(ARENA_PERM, w * h * sizeof(*grid->died_at));

	if (!grid->cells || !grid->next || !grid->died_at)
		return (alloc_error);
	grid->stride = w;
	grid->max_h = h;
	grid->w = w;
	grid->h = h;
	grid->birth = birth;
	grid->survive = survive;
	*grid_self() = grid;

	return (no_error);
}

/*
** Makes the next generation the current one by swapping the two arrays'
** pointers, without copying anything.
*/
void	grid_swap(void)
{
	t_grid	*grid;
	t_cell	*tmp;

	grid = *grid_self();
	tmp = grid->cells;
	grid->cells = grid->next;
	grid->next = tmp;
}

/*
** Kills every cell and clears every death time, so the grid becomes empty at
** once, without fading.
*/
void	grid_clear(void)
{
	t_grid *grid;

	grid = *grid_self();
	memset(grid->cells, 0, grid->stride * grid->max_h);
	memset(grid->died_at, 0,
		grid->stride * grid->max_h * sizeof(*grid->died_at));
}
