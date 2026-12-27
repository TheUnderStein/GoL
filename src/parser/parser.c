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
** Fills cfg from the command line: ./gollpaper [rule|lenia] [size density],
** everything optional. Defaults are set first (Life, B3/S23, DEFAULT_SIZE,
** DEFAULT_DENSITY), then the arguments override them: an even argc means
** argv[1] is a rule (or "lenia", any case), and size and density are always
** the last two. Prints USAGE on stderr and returns argument_error for more
** than 3 arguments or an invalid rule.
*/
t_error	parse_args(int argc, char **argv, t_data *cfg)
{
	cfg->birth = DEFAULT_BIRTH;
	cfg->survive = DEFAULT_SURVIVE;
	cfg->lenia = false;
	cfg->size = DEFAULT_SIZE;
	cfg->density = DEFAULT_DENSITY;
	cfg->ratio = 1.0;
	if (argc > 4)
		return (write(2, USAGE, sizeof(USAGE) - 1), argument_error);
	if (argc % 2 == 0)
	{
		if (SDL_strcasecmp(argv[1], "lenia") == 0)
			cfg->lenia = true;
		else if (parse_rule(argv[1], &cfg->birth, &cfg->survive) != no_error)
			return (write(2, USAGE, sizeof(USAGE) - 1), argument_error);
		argv++;
	}
	if (argc >= 3)
	{
		cfg->size = atoi(argv[1]);
		cfg->density = atoi(argv[2]);
	}
	return (no_error);
}
