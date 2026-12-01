/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:37 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 18:21:42 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <string.h>
#include "dependencies.h"
#include "gc.h"
#include "life.h"
#include "render.h"

/* One buffer reused for every frame; only grows if the grid gets bigger. */
static char	*frame_buffer(size_t size)
{
	static char		*buf = NULL;
	static size_t	cap = 0;

	if (size > cap)
	{
		buf = gc_alloc(size);
		if (!buf)
			return (cap = 0, NULL);
		cap = size;
	}
	return (buf);
}

static size_t	put(char *buf, size_t i, const char *s, size_t len)
{
	memcpy(buf + i, s, len);
	return (i + len);
}

/* Writes one row; only emits a color code when the color changes. */
static size_t	draw_row(char *buf, size_t i, size_t y, int *last)
{
	t_grid	*grid;
	size_t	x;
	int		alive;

	grid = *grid_self();
	x = 0;
	while (x < grid->w)
	{
		alive = (*cell(x, y) != 0);
		if (alive != *last)
		{
			if (alive)
				i = put(buf, i, COLOR_ALIVE, COLOR_LEN);
			else
				i = put(buf, i, COLOR_DEAD, COLOR_LEN);
			*last = alive;
		}
		i = put(buf, i, CELL_CHAR, CELL_LEN);
		x++;
	}
	buf[i++] = '\n';
	return (i);
}

t_error	render(void)
{
	t_grid	*grid;
	char	*buf;
	size_t	i;
	size_t	y;
	int		last;

	grid = *grid_self();
	if (!grid)
		return (init_error);
	buf = frame_buffer(sizeof(CLEAR_HOME) + sizeof(COLOR_RESET)
			+ grid->h * (grid->w * (COLOR_LEN + CELL_LEN) + 1));
	if (!buf)
		return (alloc_error);
	i = put(buf, 0, CLEAR_HOME, sizeof(CLEAR_HOME) - 1);
	last = -1;
	y = 0;
	while (y < grid->h)
		i = draw_row(buf, i, y++, &last);
	i = put(buf, i, COLOR_RESET, sizeof(COLOR_RESET) - 1);
	if (write(STDOUT_FILENO, buf, i) != (ssize_t)i)
		return (self_error);
	return (no_error);
}