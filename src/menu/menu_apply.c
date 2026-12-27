#include "menu.h"
#include "render.h"

/*
** Copies the Lenia rows of the draft into p. The number of rings is the
** position of the last ring that isn't 0 (a 0 between two rings is a real
** gap in the kernel), and at least 1. If every ring is 0 the kernel is empty
** and the world fades away, but nothing breaks.
*/
static void	draft_to_params(const t_menu *m, t_lenia_params *p)
{
	int	i;

	p->radius = (int)m->value[ROW_RADIUS];
	p->mu = m->value[ROW_MU];
	p->sigma = m->value[ROW_SIGMA];
	p->dt = m->value[ROW_DT];
	p->rings = 1;
	i = 0;
	while (i < LENIA_MAX_RINGS)
	{
		p->beta[i] = m->value[ROW_RING1 + i];
		if (p->beta[i] > 0)
			p->rings = i + 1;
		i++;
	}
}

/*
** Applies the draft, after Enter: copies mode, size, density and (in Life)
** the rule into cfg, rebuilds the world with world_rebuild, then in Lenia
** sets its settings from the draft and rebuilds the kernel (world_rebuild
** starts it from the defaults; the first soup is kept). ev follows the new
** mode, the selection is dropped since it belonged to the old world, the
** menu closes and the new world starts running (unpaused). Returns the first error met; the world is then unusable and
** the program must stop.
*/
t_error	menu_apply(t_data *cfg, t_event *ev)
{
	t_menu	*m;
	t_lenia	*lenia;

	m = menu_self();
	m->apply = false;
	cfg->lenia = m->value[ROW_MODE] != 0;
	cfg->size = (int)m->value[ROW_SIZE];
	cfg->density = (int)m->value[ROW_DENSITY];
	if (!cfg->lenia && parse_rule(menu_rule((int)m->value[ROW_RULE]),
		&cfg->birth, &cfg->survive) != no_error)
		return (argument_error);
	if (world_rebuild(cfg) != no_error)
		return (alloc_error);
	if (cfg->lenia)
	{
		lenia = *lenia_self();
		draft_to_params(m, &lenia->p);
		if (kernel_rebuild(lenia) != no_error)
			return (alloc_error);
	}
	ev->lenia = cfg->lenia;
	ev->has_sel = false;
	ev->selecting = false;
	m->open = false;
	ev->pause = false;
	return (no_error);
}