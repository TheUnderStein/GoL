/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid_edit.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 18:03:48 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "life.h"

/*
** Changes the width and height of the part of the grid in use, capped at the
** size it was allocated with. Nothing is reallocated. Currently unused.
*/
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

/*
** Flips the cell at (x, y): an alive cell dies and starts fading, a dead one
** comes alive. Ignores coordinates outside the grid. Currently unused: set_cell
** replaced it.
*/
void	toggle_cell(size_t x, size_t y, Uint64 now)
{
	t_grid	*grid;
	size_t	i;

	grid = *grid_self();
	if (x >= grid->w || y >= grid->h)
		return ;
	i = y * grid->stride + x;
	if (grid->cells[i].value == ALIVE)
	{
		grid->cells[i].value = DEAD;
		grid->died_at[i] = now;
	}
	else
		grid->cells[i].value = ALIVE;
}

/*
** Sets the cell at (x, y) to state (ALIVE or DEAD). A cell killed this way
** starts fading like a natural death, while a cell that was already dead keeps
** its current fade. Ignores coordinates outside the grid.
*/
void	set_cell(size_t x, size_t y, bool state, Uint64 now)
{
	t_grid	*grid;
	size_t	i;

	grid = *grid_self();
	if (x >= grid->w || y >= grid->h)
		return ;
	i = y * grid->stride + x;
	if (state == DEAD && grid->cells[i].value == ALIVE)
		grid->died_at[i] = now;
	grid->cells[i].value = state;
}
