/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rle_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 18:42:39 by adeville         ###   ########.fr       */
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
								Uint16 *birth, Uint16 *survive);

static t_error parse_body(const char *str, t_pattern *p);

t_error rle_load(const char *path);