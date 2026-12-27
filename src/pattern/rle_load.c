/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rle_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 19:31:22 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"


static const char *skip_comments(const char *str)
{
	while (*str == '#' || *str == '\n' || *str == '\r' || *str == ' ')
	{
		if (*str == '#')
		{
			while (*str && *str != '\n')
				str++;
		}
		else
			str++;
	}
	return (str);
}

static t_error	read_rule(const char *line, const char *end,
							Uint16 *birth, Uint16 *survive)
{
	const char		*rule;
	char			buffer[32];
	size_t			len;

	rule = SDL_strstr(line, "rule");
	if (!rule || rule > end)
		return (no_error);
	rule += 4;
	while (*rule == ' ' || *rule == '=')
		rule++;
	len = 0;
	while (len < sizeof(buffer) - 1
			&& rule[len] && !SDL_strchr(" ,\r\n", rule[len]))
	{
		buffer[len] = rule[len];
		len++;
	}
	buffer[len] = '\0';
	return (parse_rule(buffer, birth, survive));
}

static const char *parse_header(const char *str, t_pattern *p,
								Uint16 *birth, Uint16 *survive)
{
	const char		*end;
	unsigned long	w;
	unsigned long	h;

	if (SDL_sscanf(str, "x = %lu , y = %lu", &w, &h) != 2|| !w || !h)
		return (NULL);
	p->w = w;
	p->h = h;
	end = SDL_strchr(str, '\n');
	if (!end)
		end = str + SDL_strlen(str);
	if (read_rule(str, end, birth, survive) != no_error)
		return (NULL);
	if (*end)
		end++;
	return (end);
}

static t_error parse_body(const char *str, t_pattern *p)
{
	size_t	x;
	size_t	y;
	size_t	n;

	x = 0;
	y = 0;
	while (*str && *str != '!')
	{
		n = 1;
		if (SDL_isdigit(*str))
			n = SDL_strtoul(str, (char **)&str, 10);
		if (*str == '$')
		{
			y += n;
			x = 0;
		}
		else if (*str == 'b')
			x += n;
		while (*str == 'o' && n-- > 0 && x < p->w && y < p->h)
			p->cells[y * p->w + x++] = ALIVE;
		if (!*str || !SDL_strchr("bo$ \t\r\n", *str))
			return (argument_error);
		str++;
	}
	return (no_error);
}

/*
** Loads the RLE file at path: skips the # comments, reads the header (size and
** optional rule) and the body, then clears the grid and stamps the pattern in
** its centre. The file's rule replaces the current one; without a rule line,
** the current rule is kept. Returns file_error if the file can't be read, and
** argument_error if it isn't valid RLE or is bigger than the grid. On error
** the grid and the rule are left untouched. The pattern is read into
** ARENA_TEMP and released when the function returns.
*/
t_error rle_load(const char *path)
{
	ARENA_SCOPE;
	t_pattern	p;
	t_grid		*grid;
	char		*text;
	const char	*body;
	Uint16		rule[2];
	
	text = SDL_LoadFile(path, NULL);
	if (!text)
		return (file_error);
	grid = *grid_self();
	rule[0] = grid->birth;
	rule[1] = grid->survive;
	body = parse_header(skip_comments(text), &p, &rule[0], &rule[1]);
	if (!body || p.w > grid->w || p.h > grid->h)
		return (SDL_free(text), argument_error);
	p.cells = arena_alloc(ARENA_TEMP, p.w *p.h * sizeof(t_cell));
	if (!p.cells || parse_body(body, &p) != no_error)
		return (SDL_free(text), argument_error);
	SDL_free(text);
	grid->birth = rule[0];
	grid->survive = rule[1];
	grid_clear();
	pattern_stamp(&p, (grid->w - p.w) / 2, (grid->h - p.h) / 2);
	return (no_error);
}