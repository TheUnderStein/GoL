#include "life.h"

static size_t	wrap_prev(size_t v, size_t max)
{
	if (v == 0)
		return (max - 1);
	return (v - 1);
}

/*
** Returns the index after v on an axis of length max, going round to 0 after
** max - 1.
*/
static size_t	wrap_next(size_t v, size_t max)
{
	if (v == max - 1)
		return (0);
	return (v + 1);
}


int	count_neighbors_color(t_grid *grid, size_t x, size_t y)
{
	t_cell	*c;
	size_t	l;
	size_t	r;
	size_t	u;
	size_t	d;

	c = grid->cells + y * grid->stride;
	l = wrap_prev(x, grid->w);
	r = wrap_next(x, grid->w);
	u = wrap_prev(y, grid->h) * grid->stride;
	d = wrap_next(y, grid->h) * grid->stride;
	int sum = 0;
	int val[] = {
		grid->cells[u + l].color  *grid->cells[u + l].value,
		grid->cells[u + x].color * grid->cells[u + x].value,
		grid->cells[u + r].color * grid->cells[u + r].value,
		grid->cells[d + l].color * grid->cells[d + l].value,
		grid->cells[d + x].color * grid->cells[d + x].value,
		grid->cells[d + r].color * grid->cells[d + r].value,
		c[r].color * c[r].value,
		c[l].color * c[l].value
	};
	int i = 0;
	while (i < 8)
	{
		sum += val[i];
		i += 1;
	}
	if (sum / 3 > 255)
		return 255;
	else  
		return (sum);
} 