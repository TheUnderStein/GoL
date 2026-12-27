/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kernel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:14:13 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 20:17:36 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lenia.h"

/*
** The kernel's profile along its radius: r goes from 0 (the centre) to 1 (the
** edge). The radius is split into one band per value of LENIA_BETA; each band
** holds a smooth bump (0 at its edges, peaking in its middle) scaled by its
** value, so the kernel is a set of soft concentric rings. Outside (0, 1) it
** returns 0.
*/
static float	kernel_core(float r)
{
	static const float	beta[] = LENIA_BETA;
	int					n;
	int					i;
	float				br;

	n = sizeof(beta) / sizeof(*beta);
	if (r <= 0 || r >= 1)
		return (0);
	br = r * n;
	i = (int)br;
	br -= i;
	if (br <= 0)
		return (0);
	return (beta[i] * SDL_expf(4 - 1 / (br * (1 - br))));
}

/*
** Adds to lenia's kernel every cell of row dy (dx from -radius to radius)
** whose weight isn't 0, the weight depending on the cell's distance to the
** centre. Returns the sum of the weights added, so kernel_init can normalise
** them.
*/
static float	kernel_row(t_lenia *lenia, int dy, int radius)
{
	int		dx;
	float	w;
	float	sum;

	sum = 0;
	dx = -radius;
	while (dx <= radius)
	{
		w = kernel_core(SDL_sqrtf(dx * dx + dy * dy) / radius);
		if (w > 0)
		{
			lenia->kernel[lenia->ksize++] = (t_kcell){dx, dy, w};
			sum += w;
		}
		dx++;
	}
	return (sum);
}

/*
** Builds lenia's kernel for the given radius: the list of every offset
** (dx, dy) around a cell with a non-zero weight. The weights are then divided
** by their sum so they add up to 1: the weighted sum of a full neighbourhood
** is then 1, and of an empty one 0. Returns alloc_error if the list can't be
** allocated.
*/
t_error	kernel_init(t_lenia *lenia, int radius)
{
	int		dy;
	size_t	i;
	float	sum;

	lenia->kernel = arena_alloc(ARENA_PERM, (2 * radius + 1) * (2 * radius + 1)
						* sizeof(t_kcell));
	if (!lenia->kernel)
		return (alloc_error);
	lenia->ksize = 0;
	sum = 0;
	dy = -radius;
	while (dy <= radius)
		sum += kernel_row(lenia, dy++, radius);
	i = 0;
	while (i < lenia->ksize)
		lenia->kernel[i++].w /= sum;
	return (no_error);
}

/*
** Allocates the w x h Lenia world: the current and next values of every cell,
** all 0 (the arena zeroes memory), then stores it in lenia_self and builds
** its kernel of radius LENIA_R. Returns alloc_error if an allocation fails.
*/
t_error	lenia_init(size_t w, size_t h)
{
	t_lenia	*lenia;

	lenia = arena_alloc(ARENA_PERM, sizeof(*lenia));
	if (!lenia)
		return (alloc_error);
	lenia->w = w;
	lenia->h = h;
	lenia->cells = arena_alloc(ARENA_PERM, w * h * sizeof(float));
	lenia->next = arena_alloc(ARENA_PERM, w * h * sizeof(float));
	lenia->pad = arena_alloc(ARENA_PERM, (w + 2 * LENIA_R)
			* (h + 2 * LENIA_R) * sizeof(float));
	lenia->acc = arena_alloc(ARENA_PERM, w * sizeof(float));
	if (!lenia->cells || !lenia->next || !lenia->pad || !lenia->acc)
		return (alloc_error);
	*lenia_self() = lenia;
	return (kernel_init(lenia, LENIA_R));
}