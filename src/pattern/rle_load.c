/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rle_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 19:00:59 by adeville         ###   ########.fr       */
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
			n = SDL_stroul(str, (char **)&str, 10);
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

t_error rle_load(const char *path);