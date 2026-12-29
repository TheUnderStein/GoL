#include "menu.h"
#include "render.h"

/*
** Holds the menu. Returns its address, so it can be read and changed. It
** starts closed, with the first row selected.
*/
t_menu  *menu_self(void)
{
	static t_menu   menu;

	return (&menu);
}

/*
** Returns true for keyboard and mouse events: the ones the menu takes while
** it's open, so they don't reach the world (no painting, no camera moves, no
** shortcuts). Other events, like quitting or resizing the window, still go
** through.
*/
static bool	is_input(Uint32 type)
{
	return (type == SDL_EVENT_KEY_DOWN
			|| type == SDL_EVENT_KEY_UP
			|| type == SDL_EVENT_MOUSE_MOTION
			|| type == SDL_EVENT_MOUSE_WHEEL
			|| type == SDL_EVENT_MOUSE_BUTTON_DOWN
			|| type == SDL_EVENT_MOUSE_BUTTON_UP);
}

/*
** Opens or closes the menu with M or Tab; Esc also closes it (Esc only quits
** the program while the menu is closed). Held keys don't toggle it again.
** While the menu is open, every keyboard and mouse event is used here.
** Key presses while it's open go to menu_keys (rows and values).
** Returns true if the event was used, so event_manager doesn't pass it on.
** key is read for every event, but only used once the event is known to be a
** key press (for other events its value means nothing).
*/
bool	menu_event(SDL_Event *event)
{
	t_menu		*m;
	SDL_Keycode	key;
	m = menu_self();
	key = event->key.key;
	if (event->type == SDL_EVENT_KEY_DOWN
		&& !event->key.repeat && (key == SDLK_M 
		|| key == SDLK_TAB || (m->open && key == SDLK_ESCAPE)))
	{
		m->open = !m->open;
		return (true);
	}
	if (m->open && event->type == SDL_EVENT_KEY_DOWN)
		menu_keys(key);
	return (m->open && is_input(event->type));
}

/*
** Returns the colour of live cells, read from the menu every frame (the
** colour rows apply live, without Enter): PAL_RAINBOW if Rainbow is on,
** otherwise the Hue row's colour mixed with white by the Saturation row. Each
** channel x becomes 255 - (255 - x) * s, s going from 0 (white, the default)
** to 1 (the pure hue), with pastel shades in between.
*/
Uint32	menu_colour(void)
{
	t_menu	*m;
	Uint32	c;
	float	s;

	m = menu_self();
	if (m->value[ROW_RAINBOW])
		return (PAL_RAINBOW);
	c = hue_to_rgb((int)m->value[ROW_HUE]);
	s = m->value[ROW_SATURATION] / 100;
	return ((Uint32)(255 - (255 - RED(c)) * s) << 16
		| (Uint32)(255 - (255 - GREEN(c)) * s) << 8
		| (Uint32)(255 - (255 - BLUE(c)) * s));
}

/*
** Writes a rule mask as text in buf: letter ('B' or 'S'), then every number n
** whose bit is set in mask, in increasing order. Birth 3 and 6 gives "B36",
** an empty mask just "B". buf needs room for 11 characters (letter, 0 to 8
** and '\0').
*/
static void	mask_text(char *buf, char letter, Uint16 mask)
{
	int	n;

	*buf++ = letter;
	n = -1;
	while (++n <= 8)
		if ((mask >> n) & 1)
			*buf++ = '0' + n;
	*buf = '\0';
}

/*
** Draws one row at height y: a ">" if it's selected, its label, and its value.
** Mode is shown as Life or Lenia, Rainbow as On or Off, Rule as the preset's
** name (or Custom), Birth and Survive as their numbers ("B36"), followed when
** selected by a "_" cursor and a reminder to type 0-8. The other values use
** their row's format. The Hue row also gets a swatch of the cells' colour
** (not in rainbow mode, which has no single colour).
*/
static void	draw_row(SDL_Renderer *r, t_row row, float y)
{
	const t_item	*it;
	t_menu			*m;
	char			buf[32];
	Uint32			c;

	it = menu_item(row);
	m = menu_self();
	if (row == ROW_MODE)
		SDL_snprintf(buf, sizeof(buf), "%s", m->value[row] ? "Lenia" : "Life");
	else if (row == ROW_RULE)
		SDL_snprintf(buf, sizeof(buf), "%s", menu_rule_name(m));
	else if (row == ROW_BIRTH || row == ROW_SURVIVE)
	{
		mask_text(buf, row == ROW_BIRTH ? 'B' : 'S',
			row == ROW_BIRTH ? m->birth : m->survive);
		if (m->row == (int)row)
			SDL_strlcat(buf, "_ type 0-8", sizeof(buf));
	}
	else if (row == ROW_RAINBOW)
		SDL_snprintf(buf, sizeof(buf), "%s", m->value[row] ? "On" : "Off");
	else
		SDL_snprintf(buf, sizeof(buf), it->format, m->value[row]);
	if (m->row == (int)row)
		SDL_RenderDebugText(r, MENU_X + 8, y, ">");
	SDL_RenderDebugText(r, MENU_X + 20, y, it->label);
	SDL_RenderDebugText(r, MENU_X + 110, y, buf);
	if (row == ROW_HUE && !m->value[ROW_RAINBOW])
	{
		c = menu_colour();
		SDL_SetRenderDrawColor(r, RED(c), GREEN(c), BLUE(c), 255);
		SDL_RenderFillRect(r, &(SDL_FRect){MENU_X + 150, y, 24, 8});
		SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
	}
}

/*
** Draws the open menu over the frame: a translucent black panel with the
** title, the rows shown in the draft's mode (one MENU_LINE apart, hidden rows
** leave no gap) and the key help, in SDL's built-in 8 x 8 font, scaled by
** MENU_SCALE. Puts the render scale back to 1 afterwards so the world isn't
** affected. Called after the world is drawn and before the frame is shown.
** Does nothing while the menu is closed.
*/
void	menu_draw(void)
{
	SDL_Renderer	*r;
	t_row			row;
	float			y;

	if (!menu_self()->open)
		return ;
	r = *get_renderer();
	SDL_SetRenderScale(r, MENU_SCALE, MENU_SCALE);
	SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(r, 0, 0, 0, 200);
	SDL_RenderFillRect(r, &(SDL_FRect){MENU_X, MENU_Y, MENU_WIDTH, MENU_HEIGHT});
	SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
	y = MENU_Y + 8;
	SDL_RenderDebugText(r, MENU_X + 8, y, "GoLL-Paper settings");
	y = MENU_Y + 8 + 2 * MENU_LINE;
	row = 0;
	while (row < ROW_COUNT)
	{
		if (menu_visible(row))
		{
			draw_row(r, row, y);
			y += MENU_LINE;
		}
		row++;
	}
	SDL_RenderDebugText(r, MENU_X + 8, MENU_Y + MENU_HEIGHT - 40,
		"Up/Down: select  Left/Right: change");
	SDL_RenderDebugText(r, MENU_X + 8, MENU_Y + MENU_HEIGHT - 28,
		"Shift x10  Cmd x100  both: min/max");
	SDL_RenderDebugText(r, MENU_X + 8, MENU_Y + MENU_HEIGHT - 16,
		"Enter: apply  M: close");
	SDL_SetRenderScale(r, 1, 1);


}