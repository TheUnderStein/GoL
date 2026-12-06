/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   step.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:15:23 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 17:17:16 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lenia.h"

static float	growth(float u)
{
	float	d;

	d = (u - LENIA_MU) / LENIA_SIGMA;
	return (2 * SDL_expf(-d * d / 2) - 1);
}

static float	convolve(t_lenia *lenia, size_t x, size_t y)
{
	t_kcell	*k;
	size_t	i;
	long	nx;
	long	ny;
	float	sum;

	sum = 0;
	i = 0;
	while (i < lenia->ksize)
	{
		k = &lenia->kernel[i++];
		nx = (long)x + k->dx;
		ny = (long)y + k->dy;
		if (nx < 0)
			nx += lenia->w;
		else if (nx >= (long)lenia->w)
			nx -= lenia->w;
		if (ny < 0)
			ny += lenia->h;
		else if (ny >= (long)lenia->h)
			ny -= lenia->h;
		sum += k->w * lenia->cells[ny * lenia->w + nx];
	}
	return (sum);
}

void	lenia_step(void)
{
	t_lenia	*lenia;
	float	*tmp;
	float	v;
	size_t	i;

	lenia = *lenia_self();
	i = 0;
	while (i < lenia->w * lenia->h)
	{
		v = lenia->cells[i] + LENIA_DT
			* growth(convolve(lenia, i % lenia->w, i / lenia->w));
		lenia->next[i] = SDL_clamp(v, 0.0f, 1.0f);
		i++;
	}
	tmp = lenia->cells;
	lenia->cells = lenia->next;
	lenia->next = tmp;
}

