/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lenia.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:14:33 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 17:17:32 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lenia.h"

/*
** Returns the address of the pointer to the program's single Lenia world, so
** that lenia_init can set it and every other function can read it.
*/
t_lenia **lenia_self(void)
{
    static t_lenia	*lenia = NULL;

    return (&lenia);
}

/*
** Clears the world, then fills a size x size square in its centre: each cell
** has a density% chance of getting a random value between 0 and 1, the
** others stay 0. size is in Lenia cells and is reduced to fit the world.
*/
void	lenia_randomize(int size, int density)
{
	t_lenia	*lenia;
	float	*start;
	size_t	side;
	size_t	i;

	lenia = *lenia_self();
	SDL_memset(lenia->cells, 0, lenia->w * lenia->h * sizeof(float));
	side = 0;
	if (size > 0)
		side = SDL_min((size_t)size, SDL_min(lenia->w, lenia->h));
	start = lenia->cells + (lenia->h - side) / 2 * lenia->w
				+ (lenia->w - side) / 2;
	i = 0;
	while (i < side * side)
	{
		if (SDL_rand(100) < density)
			start[i / side * lenia->w + i % side] = SDL_randf();
		i++;
	}
}

/*
** Sets every cell of the world back to 0 at once.
*/
void	lenia_clear(void)
{
	t_lenia	*lenia;

	lenia = *lenia_self();
	SDL_memset(lenia->cells, 0, lenia->w * lenia->h * sizeof(float));
}

/*
** Paints a disc of radius LENIA_BRUSH cells centred on (cx, cy), wrapping
** round the world's edges. In draw mode each cell gets a random value between
** 0 and 1, like a small soup that new structures can grow from; in erase mode
** each cell is set to 0.
*/
void	lenia_brush(size_t cx, size_t cy, bool erase)
{
	t_lenia	*lenia;
	size_t	i;
	int		dx;
	int		dy;

	lenia = *lenia_self();
	dy = -LENIA_BRUSH;
	while (dy <= LENIA_BRUSH)
	{
		dx = -LENIA_BRUSH;
		while (dx <= LENIA_BRUSH)
		{
			if (dx * dx + dy * dy <= LENIA_BRUSH * LENIA_BRUSH)
			{
				i = (cy + lenia->h + dy) % lenia->h * lenia->w
					+ (cx + lenia->w + dx) % lenia->w;
				lenia->cells[i] = 0;
				if (!erase)
					lenia->cells[i] = SDL_randf();
			}
			dx++;
		}
		dy++;
	}
}
