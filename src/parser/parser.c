/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:25 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 23:00:46 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "life.h"

/*
** Reads a run of neighbour counts (digits 0 to 8) from arg into mask: each
** digit d sets bit d, so "23" gives 0b1100. Digits can come in any order and
** repeats are harmless. Stops at the first character that isn't 0 to 8 and
** returns its address, so the caller can check what comes next.
*/
static const char	*parse_digits(const char *arg, Uint16 *mask)
{
	*mask = 0;
	while (*arg >= '0' && *arg <= '8')
	{
		*mask |= 1 << (*arg - '0');
		arg++;
	}
	return (arg);
}

/*
** Parses a rule written as B<digits>/S<digits>, such as "B3/S23" (Conway's
** Life) or "B36/S23" (HighLife), into the birth and survive bitmasks. B and S
** can be lowercase, and either list of digits can be empty ("B2/S"). Returns
** argument_error if anything doesn't match, including leftover characters;
** birth and survive may then hold partial values.
*/
t_error	parse_rule(const char *arg, Uint16 *birth, Uint16 *survive)
{
	if (*arg != 'B' && *arg != 'b')
		return (argument_error);
	arg = parse_digits(arg + 1, birth);
	if (*arg != '/')
		return (argument_error);
	arg++;
	if (*arg != 'S' && *arg != 's')
		return (argument_error);
	arg = parse_digits(arg + 1, survive);
	if (*arg != '\0')
		return (argument_error);
	return (no_error);
}

/*
** Fills cfg from the command line: ./gol [rule] <size> <density>. The rule is
** optional and defaults to B3/S23. Returns argument_error without a message
** when the number of arguments is wrong, and with a message on stderr when the
** rule is invalid.
*/
t_error	parse_args(int argc, char **argv, t_data *cfg)
{
	if (argc < 3 || argc > 4)
		return (argument_error);
	cfg->birth = DEFAULT_BIRTH;
	cfg->survive = DEFAULT_SURVIVE;
	cfg->lenia = false;
	if (argc == 4)
	{
		if (SDL_strcmp(argv[1], "lenia") == 0 || SDL_strcmp(argv[1], "Lenia") == 0)
			cfg->lenia = true;
		else if (parse_rule(argv[1], &cfg->birth, &cfg->survive) != no_error)
			return (write(2, "Invalid rule: use "
					"B<digits>/S<digits>, e.g. B3/S23\n", 51), argument_error);
		argv++;
	}
	cfg->size = atoi(argv[1]);
	cfg->density = atoi(argv[2]);
	cfg->ratio = 1.0;
	return (no_error);
}
