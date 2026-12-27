#include "lenia.h"

/*
** The kernel's profile along its radius: r goes from 0 (the centre) to 1 (the
** edge). The radius is split into one band per value of LENIA_BETA; each band
** holds a smooth bump (0 at its edges, peaking in its middle) scaled by its
** value, so the kernel is a set of soft concentric rings. Outside (0, 1) it
** returns 0.
*/
static float	kernel_core(const t_lenia_params *params, float r)
{
	int					i;
	float				br;

	if (r <= 0 || r >= 1)
		return (0);
	br = r * params->rings;
	i = (int)br;
	br -= i;
	if (br <= 0)
		return (0);
	return (params->beta[i] * SDL_expf(4 - 1 / (br * (1 - br))));
}

/*
** Adds to lenia's kernel every cell of row dy (dx from -radius to radius)
** whose weight isn't 0, the weight depending on the cell's distance to the
** centre. Returns the sum of the weights added, so kernel_init can normalise
** them.
*/
static float	kernel_row(t_lenia *lenia, int dy, int radius)
{
	int		dx;
	float	w;
	float	sum;

	sum = 0;
	dx = -radius;
	while (dx <= radius)
	{
		w = kernel_core(&lenia->p, SDL_sqrtf(dx * dx + dy * dy) / radius);
		if (w > 0)
		{
			lenia->kernel[lenia->ksize++] = (t_kcell){dx, dy, w};
			sum += w;
		}
		dx++;
	}
	return (sum);
}

/*
** Builds lenia's kernel for radius lenia->p.radius in ARENA_KERNEL (called by
** kernel_rebuild, which frees the old one first): the list of every offset
** (dx, dy) around a cell with a non-zero weight. The weights are then divided
** by their sum so they add up to 1: the weighted sum of a full neighbourhood
** is then 1, and of an empty one 0. Returns alloc_error if the list can't be
** allocated.
*/
static t_error	kernel_init(t_lenia *lenia)
{
	int		radius;
	int		dy;
	size_t	i;
	float	sum;

	radius = lenia->p.radius;
	lenia->kernel = arena_alloc(ARENA_KERNEL, (2 * radius + 1) * (2 * radius + 1)
						* sizeof(t_kcell));
	if (!lenia->kernel)
		return (alloc_error);
	lenia->ksize = 0;
	sum = 0;
	dy = -radius;
	while (dy <= radius)
		sum += kernel_row(lenia, dy++, radius);
	i = 0;
	while (i < lenia->ksize)
		lenia->kernel[i++].w /= sum;
	return (no_error);
}

/*
** (Re)builds everything that depends on the radius and the rings: frees the
** old padded copy and kernel (ARENA_KERNEL), allocates a padded copy for the
** current lenia->p.radius, then builds the kernel. The cells are kept, so it
** can be called while the world runs, after changing lenia->p.radius or
** lenia->p.beta. Returns alloc_error on failure.
*/
t_error	kernel_rebuild(t_lenia *lenia)
{
	arena_clear(ARENA_KERNEL);
	lenia->pad = arena_alloc(ARENA_KERNEL, (lenia->w + 2 * lenia->p.radius)
			* (lenia->h + 2 * lenia->p.radius) * sizeof(float));
	if (!lenia->pad)
		return (alloc_error);
	return (kernel_init(lenia));
}

/*
** Allocates the w x h Lenia world in ARENA_WORLD: the current and next values
** of every cell, all 0 (the arena zeroes memory), and the row accumulator.
** Its settings (lenia->p) start from the LENIA_ macros, the number of rings
** being counted from LENIA_BETA, so a rebuild resets them. Then stores the
** world in lenia_self and builds its padded copy and kernel with
** kernel_rebuild. Returns alloc_error if an allocation fails.
*/
t_error	lenia_init(size_t w, size_t h)
{
	static const float	beta[] = LENIA_BETA;
	t_lenia	*lenia;

	lenia = arena_alloc(ARENA_WORLD, sizeof(*lenia));
	if (!lenia)
		return (alloc_error);
	lenia->w = w;
	lenia->h = h;
	lenia->p = (t_lenia_params){LENIA_R, sizeof(beta) / sizeof(*beta),
		LENIA_MU, LENIA_SIGMA, LENIA_DT, LENIA_BETA};
	lenia->cells = arena_alloc(ARENA_WORLD, w * h * sizeof(float));
	lenia->next = arena_alloc(ARENA_WORLD, w * h * sizeof(float));
	lenia->acc = arena_alloc(ARENA_WORLD, w * sizeof(float));
	if (!lenia->cells || !lenia->next || !lenia->acc)
		return (alloc_error);
	*lenia_self() = lenia;
	return (kernel_rebuild(lenia));
}