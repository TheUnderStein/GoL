#include "menu.h"
#include "lenia.h"

/*
** Returns the description of one row of the menu. The table is in display
** order and has one entry per value of t_row. Mode, Rule, Birth, Survive and
** Rainbow are shown by name or as text rather than with their format (see
** draw_row). Birth and Survive have no value of their own (limits 0): they
** show the draft's rule masks, changed by typing digits. Speed is a
** percentage of the mode's normal speed (STEP_MS for Life, LENIA_MS for
** Lenia). Hue is in degrees, Saturation goes from white (0 %) to the pure hue
** (100 %).
*/
const t_item    *menu_item(t_row row)
{
	static const t_item items[ROW_COUNT] = {
	{"Mode", "", 1, 0, 1, SHOW_BOTH},
	{"Speed", "%.0f %%", 10, 10, 1000, SHOW_BOTH},
	{"Size", "%.0f", 1, 0, 1000, SHOW_BOTH},
	{"Density", "%.0f %%", 1, 0, 100, SHOW_BOTH},
	{"Rule", "", 1, 0, MENU_RULES - 1, SHOW_LIFE},
	{"Birth", "", 0, 0, 0, SHOW_LIFE},
	{"Survive", "", 0, 0, 0, SHOW_LIFE},
	{"Radius", "%.0f", 1, 2, 40, SHOW_LENIA},
	{"Mu", "%.3f", 0.005f, 0.01f, 1, SHOW_LENIA},
	{"Sigma", "%.3f", 0.001f, 0.001f, 0.5f, SHOW_LENIA},
	{"dt", "%.2f", 0.01f, 0.01f, 1, SHOW_LENIA},
	{"Ring 1", "%.2f", 0.05f, 0, 1, SHOW_LENIA},
	{"Ring 2", "%.2f", 0.05f, 0, 1, SHOW_LENIA},
	{"Ring 3", "%.2f", 0.05f, 0, 1, SHOW_LENIA},
	{"Hue", "%.0f", 5, 0, 359, SHOW_BOTH},
	{"Saturation", "%.0f %%", 5, 0, 100, SHOW_BOTH},
	{"Rainbow", "", 1, 0, 1, SHOW_BOTH}};

	return (&items[row]);
}

/*
** Fills the menu's draft from the program's settings: speed at 100 %, mode,
** size, density and the rule masks from cfg, the Lenia values from the LENIA_
** macros (up to 3 rings, the others 0, meaning off), and the colour rows at 0
** (white, no rainbow). The Rule row starts on the preset matching cfg's rule,
** or on the first one if none does; it then shows Custom, since its name
** comes from the masks (see menu_rule_name). Every value is then kept within
** its row's limits, so out-of-range arguments (./gollpaper 5000 50) show as
** the nearest allowed value.
*/
void    menu_init(const t_data *cfg)
{
	static const float  beta[] = LENIA_BETA;
	const t_item		*it;
	t_menu				*m;
	Uint16				b;
	Uint16				s;
	int					i;

	m = menu_self();
	m->value[ROW_MODE] = cfg->lenia;
	m->value[ROW_SPEED] = 100;
	m->value[ROW_SIZE] = cfg->size;
	m->value[ROW_DENSITY] = cfg->density;
	m->birth = cfg->birth;
	m->survive = cfg->survive;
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
	i = -1;
	while (++i < ROW_COUNT)
	{
		it = menu_item(i);
		m->value[i] = SDL_clamp(m->value[i], it->min, it->max);
	}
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
** Lowers (dir -1) or raises (dir +1) the value of row, kept within the row's
** limits. The modifiers held set how far: 1 step alone, 10 with Shift, 100
** with Ctrl or Cmd, and straight to the min or max with Shift and Ctrl/Cmd
** together (a jump of the whole range always lands on a limit once clamped).
** Cmd counts as Ctrl because macOS keeps Ctrl + arrows for switching desktops.
** Does nothing on Birth and Survive, which are changed by typing digits
** instead (menu_digit). On Rule, the new preset fills the draft's masks.
** Every row except the live ones (Speed and the colour rows, which come last
** in t_row) sets dirty, so the next Enter rebuilds the world.
** Used by the menu's Left/Right and by the + and - keys outside it (speed).
*/
void	menu_change(t_row row, int dir)
{
	t_menu			*m;
	const t_item	*it;
	SDL_Keymod		mod;
	float			step;

	m = menu_self();
	it = menu_item(row);
	mod = SDL_GetModState();
	step = it->step;
	if (row == ROW_BIRTH || row == ROW_SURVIVE)
		return ;
	if ((mod & SDL_KMOD_SHIFT) && (mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)))
		step = it->max - it->min;
	else if (mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI))
		step *= 100;
	else if (mod & SDL_KMOD_SHIFT)
		step *= 10;
	m->value[row] = SDL_clamp(m->value[row] + dir * step, it->min, it->max);
	if (row == ROW_RULE)
		parse_rule(menu_rule((int)m->value[row]), &m->birth, &m->survive);
	if (row != ROW_SPEED && row < ROW_HUE)
		m->dirty = true;
}

/*
** Handles a key press while the menu is open. Up/Down move to the previous or
** next shown row, wrapping around. Left/Right change the selected value with
** menu_change. Enter sets apply, so the main loop can apply the draft. On the
** Birth and Survive rows, the digits 0 to 8 switch that number on or off and
** Backspace switches them all off (menu_digit, menu_clear_digits; elsewhere
** they do nothing). Digits are read as key codes: on layouts where the number
** row needs Shift (French AZERTY), SDL still reports them as digits.
*/
void menu_keys(SDL_Keycode key)
{
	t_menu			*m;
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
	dir = (key == SDLK_RIGHT) - (key == SDLK_LEFT);
	if (dir)
		menu_change(m->row, dir);
	else if (key == SDLK_RETURN || key == SDLK_KP_ENTER)
		m->apply = true;
	else if (key >= SDLK_0 && key <= SDLK_8)
		menu_digit(key - SDLK_0);
	else if (key == SDLK_BACKSPACE)
		menu_clear_digits();
}