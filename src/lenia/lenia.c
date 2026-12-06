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

