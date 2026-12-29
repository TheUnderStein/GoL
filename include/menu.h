#ifndef MENU_H
# define MENU_H

# include "dependencies.h"
# include "parser.h"
# include "event.h"

# define MENU_SCALE		2
# define MENU_X			20
# define MENU_Y			20
# define MENU_WIDTH		290
# define MENU_HEIGHT	256
# define MENU_LINE		12
# define MENU_RULES		8

/* Sizes and positions above are in units scaled by MENU_SCALE. MENU_LINE is
** the height of one row, MENU_RULES the number of preset Life rules. */

/* The menu's rows, in display order. */
typedef enum e_row {
	ROW_MODE, ROW_SPEED, ROW_SIZE, ROW_DENSITY, ROW_RULE,
	ROW_BIRTH, ROW_SURVIVE, ROW_RADIUS, 
	ROW_MU, ROW_SIGMA, ROW_DT,
	ROW_RING1, ROW_RING2, ROW_RING3,
	ROW_HUE, ROW_SATURATION, ROW_RAINBOW,
	ROW_COUNT
}	t_row;

/* Which mode a row is shown in. */
typedef enum e_show {
	SHOW_BOTH, SHOW_LIFE, SHOW_LENIA
}	t_show;

/* How a row is shown and changed: label, printf format of its value, step of
** one Left/Right press (see menu_change for the modifiers), limits, and the
** mode it's shown in. */
typedef struct s_item {
	const char	*label;
	const char	*format;
	float		step;
	float		min;
	float		max;
	t_show		show;
}	t_item;

/* State of the settings menu drawn over the world: open or not, whether Enter
** asked to apply the draft, whether the draft changed a setting that needs a
** new world (dirty), the selected row, a draft of every setting (one value
** per row) and the draft's Life rule as birth/survive masks (shown by the
** Birth and Survive rows). Speed and the colour rows are the exception:
** they're read live by the main loop, so they take effect without Enter and
** never rebuild the world. */
typedef struct s_menu {
	bool	open;
	bool	apply;
	bool	dirty;
	int		row;
	float	value[ROW_COUNT];
	Uint16	birth;
	Uint16	survive;
}	t_menu;

/* Address of the program's single menu (starts closed). */
t_menu			*menu_self(void);

/* Opens/closes the menu, and swallows keyboard and mouse input while open. */
bool			menu_event(SDL_Event *event);

/* Draws the menu over the current frame, if it's open. */
void			menu_draw(void);

/* Description of one row of the menu. */
const t_item	*menu_item(t_row row);

/* The i-th preset Life rule, as "B3/S23". */
const char		*menu_rule(int i);

/* Fills the menu's draft from the current settings. */
void			menu_init(const t_data *cfg);

/* True if the row is shown in the draft's mode. */
bool			menu_visible(t_row row);

/* Moves a row's value down (dir -1) or up (+1): 1 step, x10 with Shift, x100
** with Ctrl/Cmd, to the min/max with both. */
void			menu_change(t_row row, int dir);

/* Up/Down select a row, Left/Right change it, Enter asks to apply, digits
** and Backspace edit Birth/Survive. */
void			menu_keys(SDL_Keycode key);

/* Applies the draft: rebuilds the world if needed, closes the menu. */
t_error			menu_apply(t_data *cfg, t_event *ev);

/* Colour of live cells from the Hue, Saturation and Rainbow rows. */
Uint32			menu_colour(void);

/* Name of the draft's rule ("Conway", ...), or "Custom" if it's no preset. */
const char		*menu_rule_name(const t_menu *m);

/* On the Birth or Survive row, switches the number n (0 to 8) on or off. */
void			menu_digit(int n);

/* On the Birth or Survive row, switches all its numbers off. */
void			menu_clear_digits(void);
# endif