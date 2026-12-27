/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rle_save.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 18:34:46 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"

/*
** Writes one run of RLE: count copies of tag, where tag is 'b' (dead cell), 'o'
** (live cell) or '$' (end of row). The count is left out when it's 1, as the
** format allows ("o" rather than "1o"), and nothing is written for 0.
*/
static void write_run(SDL_IOStream *io, size_t count, char tag)
{
	if (count == 0)
		return ;
	if (count > 1)
		SDL_IOprintf(io, "%zu", count);
	SDL_IOprintf(io, "%c", tag);
}

/*
** Writes the rule in B/S notation, the reverse of parse_rule: every bit n set
** in birth or survive becomes the digit n, in increasing order. B3/S23 masks
** give "B3/S23"; an empty mask gives an empty list ("B2/S").
*/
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

/*
** Writes row y of p as runs of 'b' and 'o', leaving out the dead cells at the
** end of the row (RLE fills rows up to the width with dead cells). Row ends are
** not written straight away: *ends counts them, and they are written as one run
** ("3$") just before the next row that has a live cell. An empty row writes
** nothing.
*/
static void write_row(SDL_IOStream *io, t_pattern *p, size_t y, size_t *ends)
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
			run++;
		write_run(io, run, row[x] == ALIVE ? 'o' : 'b');
		x += run;
	}
}

/*
** Saves every live cell of the grid to the file at path, in RLE format: a #N
** name line, a header with the pattern's size and the current rule, then the
** rows and a final '!'. Returns not_found_error if the grid is empty (no file
** is created), alloc_error if the pattern can't be allocated, and file_error if
** the file can't be opened or written. The pattern is copied in ARENA_TEMP and
** released when the function returns.
*/
t_error rle_save(const char *path)
{
	ARENA_SCOPE;
	t_pattern		p;
	SDL_IOStream	*io;
	t_error			error;
	size_t			ends;
	size_t			y;

	error = pattern_from_live(ARENA_TEMP, &p);
	if (error != no_error)
		return (error);
	io = SDL_IOFromFile(path, "w");
	if (!io)
		return (file_error);
	SDL_IOprintf(io, "#N GoLL-Paper save\nx = %zu, y = %zu, rule = ", p.w, p.h);
	write_rule(io, (*grid_self())->birth, (*grid_self())->survive);
	SDL_IOprintf(io, "\n");
	ends = 0;
	y = 0;
	while (y < p.h)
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

/*
** Builds the path of a new save file into buffer: the game's save folder, given
** by SDL_GetPrefPath (created if missing; on macOS ~/Library/Application
** Support/TheUnderStein/GoLL-Paper/), plus the current local date and time,
** like "2026-12-05_14-30-12.rle". Zero-padded fields make alphabetical order
** match date order. Returns file_error if the folder or the time can't be
** found, or if buffer is too small for the path.
*/
t_error save_path(char *buffer, size_t size)
{
	char			*dir;
	SDL_Time		ticks;
	SDL_DateTime	dt;
	int				len;

	dir = SDL_GetPrefPath("TheUnderStein", "GoLL-Paper");
	if (!dir)
		return (file_error);
	if (!SDL_GetCurrentTime(&ticks) || !SDL_TimeToDateTime(ticks, &dt, true))
		return (SDL_free(dir), file_error);
	len = SDL_snprintf(buffer, size, "%s%04d-%02d-%02d_%02d-%02d-%02d.rle", dir,
					dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
	SDL_free(dir);
	if (len < 0 || (size_t)len >= size)
		return (file_error);
	return (no_error);
}
