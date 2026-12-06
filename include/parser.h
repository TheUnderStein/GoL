/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:36:03 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 18:03:54 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "dependencies.h"
# include "error.h"

typedef struct s_data {
	Uint64	step_ms;
	float	ratio;
	int		width;
	int		height;
	int		size;
	int		density;
	Uint16	birth;
	Uint16	survive;
	bool	lenia;
	
} t_data;

/* Parses "B<digits>/S<digits>" (e.g. B3/S23) into the two rule masks. */
t_error	parse_rule(const char *str, Uint16 *birth, Uint16 *survive);

/* Fills cfg from ./gol [rule] <size> <density>; rule defaults to B3/S23. */
t_error	parse_args(int argc, char **argv, t_data *cfg);

#endif 