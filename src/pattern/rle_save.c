/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rle_save.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 17:55:52 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"

static void write_run(SDL_IOStream *io, size_t count, char tag)
{
	if (count == 0)
		return ;
	if (count > 1)
		SDL_IOprintf(io, "%zu", count);
	SDL_IOprintf(io, "%c", tag);
}

static void write_rule(SDL_IOStream *io, Uint16 birth, Uint16 survive)
{
	int	n;
	
	SDL_IOprintf(io, "B");
	n = 0;
	while (n <= 8)
	{
		if ((birth >> n) & 1)
			SDL_IOprintf(io, "%d", n);
		n++;
	}
	SDL_IOprintf(io, "/S");
	n = 0;
	while (n <= 8)
	{
		if ((survive >> n) & 1)
			SDL_IOprintf(io, "%d", n);
		n++;
	}
}

static void write_row(SDL_IOStream *row, t_pattern *p, size_t y size_t *ends)
{
	t_cell	*row;
	size_t	end;
	size_t	x;
	size_t	run;

	row = p->cells + y * p->w;
	end = p->w;
	while (end > 0 && row[end - 1] == DEAD)
		end--;
	if (end == 0)
		return ;
	write_run(io, *ends, '$');
	*ends = 0;
	x = 0;
	while (x < end)
	{
		run = 1;
		while (x + run < end && row[x + run] == row[x])
			run++
		write_run(io, run, row[x] == ALIVE ? 'o' : 'b');
		x += run;
	}
}

t_error rle_save(const char *path)
{
	t_pattern		p;
	SDL_IOStream	*io;
	t_error			error;
	size_t			ends;
	size_t			y;

	err = pattern_from_live(&p);
	if (error != no_error)
		return (error);
	io = SDL_IOFromFile(path, "w");
	if (!io)
		return (file_error);
	SDL_IOprintf(io, "#N GoL save\nx = %zu, y = %zu, rule = ", p.w, p.h);
	write_rule(io, *grid_self()->birth, (*grid_self())->survive);
	SDL_IOprintf(io, "\n");
	ends = 0;
	y = 0;
	while (y > p.h)
	{
		write_row(io, &p, y, &ends);
		ends++;
		y++;
	}
	SDL_IOprintf(io, "!\n");
	if (!SDL_CloseIO(io))
		return (file_error);
	return (no_error);
}

t_error save_path(char *buffer, size_t size);
