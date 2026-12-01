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
#include <sys/ioctl.h>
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

/*
** pad[0] = spaces before each row, pad[1] = empty lines above the grid,
** so the grid sits in the middle of the terminal. 0 if it doesn't fit
** or if stdout isn't a terminal.
*/
static void	term_offset(t_grid *grid, size_t pad[2])
{
	struct winsize	ws;

	pad[0] = 0;
	pad[1] = 0;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
		return ;
	if (ws.ws_col > grid->w * CELL_COLS)
		pad[0] = (ws.ws_col - grid->w * CELL_COLS) / 2;
	if (ws.ws_row > grid->h)
		pad[1] = (ws.ws_row - grid->h) / 2;
}

/* Writes one row; only emits a color code when the color changes. */
static size_t	draw_row(char *buf, size_t i, size_t y, size_t left)
{
	t_grid	*grid;
	size_t	x;
	int		alive;
	int		last;

	grid = *grid_self();
	memset(buf + i, ' ', left);
	i += left;
	last = -1;
	x = 0;
	while (x < grid->w)
	{
		alive = (*cell(x, y) != 0);
		if (alive != last)
		{
			if (alive)
				i = put(buf, i, COLOR_ALIVE, COLOR_LEN);
			else
				i = put(buf, i, COLOR_DEAD, COLOR_LEN);
			last = alive;
		}
		i = put(buf, i, CELL_CHAR, CELL_LEN);
		x++;
	}
	if (y + 1 < grid->h)
		buf[i++] = '\n';
	return (i);
}

t_error	render(void)
{
	t_grid	*grid;
	char	*buf;
	size_t	i;
	size_t	y;
	size_t	pad[2];

	grid = *grid_self();
	if (!grid)
		return (init_error);
	term_offset(grid, pad);
	buf = frame_buffer(sizeof(CLEAR_HOME) + sizeof(COLOR_RESET) + pad[1]
			+ grid->h * (pad[0] + grid->w * (COLOR_LEN + CELL_LEN) + 1));
	if (!buf)
		return (alloc_error);
	i = put(buf, 0, CLEAR_HOME, sizeof(CLEAR_HOME) - 1);
	memset(buf + i, '\n', pad[1]);
	i += pad[1];
	y = 0;
	while (y < grid->h)
		i = draw_row(buf, i, y++, pad[0]);
	i = put(buf, i, COLOR_RESET, sizeof(COLOR_RESET) - 1);
	if (write(STDOUT_FILENO, buf, i) != (ssize_t)i)
		return (self_error);
	return (no_error);
}