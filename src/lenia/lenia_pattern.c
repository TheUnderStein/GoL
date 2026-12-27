/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lenia_pattern.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 20:40:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 20:40:00 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lenia.h"

/*
** Copies the area rectangle of the Lenia world into out, wrapping round the
** world's edges. Each value (0 to 1) is stored as a byte from 0 to 255, so
** the clipboard can hold it like a Life pattern; the rounding (at most 1/510)
** can't be seen and barely changes how the pattern evolves. Returns
** argument_error for an empty area and alloc_error if out can't be allocated.
** Its cells are allocated in arena id.
*/
t_error	lenia_from_area(t_arena id, t_area area, t_pattern *out)
{
	t_lenia	*lenia;
	size_t	gx;
	size_t	gy;
	size_t	i;

	if (!area.w || !area.h)
		return (argument_error);
	lenia = *lenia_self();
	out->w = area.w;
	out->h = area.h;
	out->cells = arena_alloc(id, area.w * area.h * sizeof(t_cell));
	if (!out->cells)
		return (alloc_error);
	i = 0;
	while (i < area.w * area.h)
	{
		gx = (area.x + i % area.w) % lenia->w;
		gy = (area.y + i / area.w) % lenia->h;
		out->cells[i] = (t_cell)(lenia->cells[gy * lenia->w + gx] * 255
				+ 0.5f);
		i++;
	}
	return (no_error);
}

/*
** Writes pattern p into the Lenia world with its top-left corner at (x, y),
** replacing the values under it and wrapping round the world's edges. Each
** byte is turned back into a value between 0 and 1.
*/
void	lenia_stamp(t_pattern *p, size_t x, size_t y)
{
	t_lenia	*lenia;
	size_t	gx;
	size_t	gy;
	size_t	i;

	lenia = *lenia_self();
	i = 0;
	while (i < p->w * p->h)
	{
		gx = (x + i % p->w) % lenia->w;
		gy = (y + i / p->w) % lenia->h;
		lenia->cells[gy * lenia->w + gx] = p->cells[i] / 255.0f;
		i++;
	}
}
