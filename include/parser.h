/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:36:03 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 02:09:31 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "dependencies.h"
# include "error.h"

typedef struct s_data {
	float	ratio;
	int		width;
	int		height;
	int		size;
	int		density;
	Uint16	birth;
	Uint16	survive;
} t_data;

/* Parses "B<digits>/S<digits>" (e.g. B3/S23) into the two rule masks. */
t_error	parse_rule(const char *str, Uint16 *birth, Uint16 *survive);

/* Fills cfg from ./gol [rule] <size> <density>; rule defaults to B3/S23. */
t_error	parse_args(int argc, char **argv, t_data *cfg);

#endif 