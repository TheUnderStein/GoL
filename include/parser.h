#ifndef PARSER_H
# define PARSER_H

# include "dependencies.h"
# include "error.h"

# define DEFAULT_SIZE		200
# define DEFAULT_DENSITY	30
# define USAGE				"usage: ./gollpaper [B<digits>/S<digits> | lenia] [size density]\n"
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

/* Fills cfg from ./gollpaper [rule|lenia] [size density]; all optional. */
t_error	parse_args(int argc, char **argv, t_data *cfg);

#endif 