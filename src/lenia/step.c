/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   step.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:15:23 by adeville          #+#    #+#             */
/*   Updated: 2026/12/27 17:51:32 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lenia.h"

/*
** Lenia's growth function: how much a cell grows given u, the weighted sum
** of its neighbourhood. Returns +1 when u is exactly p->mu, and falls
** smoothly towards -1 as u moves away from it (p->sigma sets how fast).
** It plays the part of Life's "2 or 3 neighbours" rule.
*/
static float	growth(const t_lenia_params *p, float u)
{
	float	d;

	d = (u - p->mu) / p->sigma;
	return (2 * SDL_expf(-d * d / 2) - 1);
}

/*
** Copies the world into lenia->pad with a border of lenia->p.radius cells on
** every side, filled with the cells from the opposite edges. The convolution
** can then read any neighbour without checking for the edges or wrapping its
** coordinates.
*/
static void	fill_padding(t_lenia *lenia)
{
	size_t	pw;
	size_t	sy;
	size_t	x;
	size_t	y;

	pw = lenia->w + 2 * lenia->p.radius;
	y = 0;
	while (y < lenia->h + 2 * lenia->p.radius)
	{
		sy = (y + lenia->h - lenia->p.radius) % lenia->h * lenia->w;
		x = 0;
		while (x < pw)
		{
			lenia->pad[y * pw + x] = lenia->cells[sy
				+ (x + lenia->w - lenia->p.radius) % lenia->w];
			x++;
		}
		y++;
	}
}

/*
** Fills lenia->acc with the weighted sum of the neighbourhood of every cell
** of row y. Loops over the kernel entries and, for each one, adds its weight
** times the matching shifted row of the padded world. The inner loop reads
** memory in order with no branch, so the compiler can do several cells per
** instruction.
*/
static void	convolve_row(t_lenia *lenia, size_t y)
{
	t_kcell		*k;
	const float	*src;
	size_t		pw;
	size_t		i;
	size_t		x;

	pw = lenia->w + 2 * lenia->p.radius;
	SDL_memset(lenia->acc, 0, lenia->w * sizeof(float));
	i = 0;
	while (i < lenia->ksize)
	{
		k = &lenia->kernel[i++];
		src = lenia->pad + (y + lenia->p.radius + k->dy) * pw + lenia->p.radius + k->dx;
		x = 0;
		while (x < lenia->w)
		{
			lenia->acc[x] += k->w * src[x];
			x++;
		}
	}
}

/*
** Advances the world by one step: every cell's value changes by lenia->p.dt
** times its growth, and is kept between 0 and 1. The new values are written
** to next (so every cell reads the old ones), then next becomes current.
*/
void	lenia_step(void)
{
	t_lenia	*lenia;
	float	*tmp;
	float	v;
	size_t	x;
	size_t	y;

	lenia = *lenia_self();
	fill_padding(lenia);
	y = 0;
	while (y < lenia->h)
	{
		convolve_row(lenia, y);
		x = 0;
		while (x < lenia->w)
		{
			v = lenia->cells[y * lenia->w + x] + lenia->p.dt
				* growth(&lenia->p, lenia->acc[x]);
			lenia->next[y * lenia->w + x] = SDL_clamp(v, 0.0f, 1.0f);
			x++;
		}
		y++;
	}
	tmp = lenia->cells;
	lenia->cells = lenia->next;
	lenia->next = tmp;
}

