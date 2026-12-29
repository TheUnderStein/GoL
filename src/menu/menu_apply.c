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
** Makes a new world from the draft: copies mode, rule masks, size and density
** into cfg, rebuilds the world with world_rebuild, then in Lenia sets its
** settings from the draft and rebuilds the kernel (world_rebuild starts it
** from the defaults; the first soup is kept). The masks are copied in Lenia
** too: Lenia ignores them, and going back to Life keeps the rule. Returns
** alloc_error if a rebuild fails.
*/
static t_error	rebuild_world(t_data *cfg, const t_menu *m)
{
	t_lenia	*lenia;

	cfg->lenia = m->value[ROW_MODE] != 0;
	cfg->birth = m->birth;
	cfg->survive = m->survive;
	cfg->size = (int)m->value[ROW_SIZE];
	cfg->density = (int)m->value[ROW_DENSITY];
	if (world_rebuild(cfg) != no_error)
		return (alloc_error);
	if (cfg->lenia)
	{
		lenia = *lenia_self();
		draft_to_params(m, &lenia->p);
		if (kernel_rebuild(lenia) != no_error)
			return (alloc_error);
	}
	return (no_error);
}

/*
** Applies the draft, after Enter. The world is rebuilt (rebuild_world) only
** if a setting that needs it changed since the last apply (dirty): Enter
** after changing only Speed or the colours, which already apply live, keeps
** the running world. After a rebuild ev follows the new mode and the
** selection is dropped, since it belonged to the old world. In both cases the
** menu closes and the world runs (unpaused). Returns alloc_error if the
** rebuild fails; the world is then unusable and the program must stop.
*/
t_error	menu_apply(t_data *cfg, t_event *ev)
{
	t_menu	*m;

	m = menu_self();
	m->apply = false;
	if (m->dirty)
	{
		if (rebuild_world(cfg, m) != no_error)
			return (alloc_error);
		ev->lenia = cfg->lenia;
		ev->has_sel = false;
		ev->selecting = false;
		m->dirty = false;
	}
	m->open = false;
	ev->pause = false;
	return (no_error);
}