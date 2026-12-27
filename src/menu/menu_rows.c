#include "menu.h"
#include "lenia.h"

/*
** Returns the description of one row of the menu. The table is in display
** order and has one entry per value of t_row. Mode and Rule are shown by
** name rather than with their format (see draw_row).
*/
const t_item    *menu_item(t_row row)
{
	static const t_item items[ROW_COUNT] = {
	{"Mode", "", 1, 0, 1, SHOW_BOTH},
	{"Size", "%.0f", 10, 0, 1000, SHOW_BOTH},
	{"Density", "%.0f %%", 5, 0, 100, SHOW_BOTH},
	{"Rule", "", 1, 0, MENU_RULES - 1, SHOW_LIFE},
	{"Radius", "%.0f", 1, 2, 40, SHOW_LENIA},
	{"Mu", "%.3f", 0.005f, 0.01f, 1, SHOW_LENIA},
	{"Sigma", "%.3f", 0.001f, 0.001f, 0.5f, SHOW_LENIA},
	{"dt", "%.2f", 0.01f, 0.01f, 1, SHOW_LENIA},
	{"Ring 1", "%.2f", 0.05f, 0, 1, SHOW_LENIA},
	{"Ring 2", "%.2f", 0.05f, 0, 1, SHOW_LENIA},
	{"Ring 3", "%.2f", 0.05f, 0, 1, SHOW_LENIA}};

	return (&items[row]);
}

/*
** Returns the i-th preset rule, i going from 0 to MENU_RULES - 1: Conway's
** Life, HighLife, Day & Night, Seeds, Replicator, Life without death, Morley
** and Diamoeba.
*/
const char  *menu_rule(int i)
{
	static const char   *rules[MENU_RULES] = {"B3/S23", "B36/S23",
		"B3678/S34678", "B2/S", "B1357/S1357", "B3/S012345678",
		"B368/S245", "B35678/S5678"};
	
		return (rules[i]);
}

/*
** Fills the menu's draft from the program's settings: mode, size and density
** from cfg, the Lenia values from the LENIA_ macros (up to 3 rings, the
** others 0, meaning off). The Rule row points to the preset matching cfg's
** rule, or to Conway's Life if it isn't one of them.
*/
void    menu_init(const t_data *cfg)
{
	static const float  beta[] = LENIA_BETA;
	t_menu				*m;
	Uint16				b;
	Uint16				s;
	int					i;

	m = menu_self();
	m->value[ROW_MODE] = cfg->lenia;
	m->value[ROW_SIZE] = cfg->size;
	m->value[ROW_DENSITY] = cfg->density;
	m->value[ROW_RADIUS] = LENIA_R;
	m->value[ROW_MU] = LENIA_MU;
	m->value[ROW_SIGMA] = LENIA_SIGMA;
	m->value[ROW_DT] = LENIA_DT;
	i = -1;
	while (++i < 3 && i < (int)(sizeof(beta) / sizeof(*beta)))
		m->value[ROW_RING1 + i] = beta[i];
	i = -1;
	while (++i < MENU_RULES)
		if (parse_rule(menu_rule(i), &b, &s) == no_error
			&& b == cfg->birth && s == cfg->survive)
			m->value[ROW_RULE] = i;
}

/*
** Returns true if the row is shown: rows for both modes always are, the
** others only when the draft's mode matches.
*/
bool	menu_visible(t_row row)
{
	t_show	show;
	show = menu_item(row)->show;
	if (show == SHOW_BOTH)
		return (true);
	return ((show == SHOW_LENIA) == (menu_self()->value[ROW_MODE] != 0));
}

/*
** Handles a key press while the menu is open. Up/Down move to the previous or
** next shown row, wrapping around. Left/Right lower or raise the selected
** value by its step (10 steps with Shift), kept within its limits. Enter sets
** apply, so the main loop can rebuild the world with the draft.
*/
void menu_keys(SDL_Keycode key)
{
	t_menu			*m;
	const t_item	*it;
	float			step;
	int				dir;

	m = menu_self();
	dir = (key == SDLK_DOWN) - (key == SDLK_UP);
	if (dir)
	{
		m->row = (m->row + dir + ROW_COUNT) % ROW_COUNT;
		while (!menu_visible(m->row))
			m->row = (m->row + dir + ROW_COUNT) % ROW_COUNT;
		return ;
	}
	it = menu_item(m->row);
	step = it->step;
	if (SDL_GetModState() & SDL_KMOD_SHIFT)
		step *= 10;
	dir = (key == SDLK_RIGHT) - (key == SDLK_LEFT);
	if (dir)
		m->value[m->row] = SDL_clamp(m->value[m->row] + dir * step,
		it->min, it->max);
	else if (key == SDLK_RETURN || key == SDLK_KP_ENTER)
			m->apply = true;
}