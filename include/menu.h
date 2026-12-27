#ifndef MENU_H
# define MENU_H

# include "dependencies.h"
# include "parser.h"

# define MENU_SCALE		2
# define MENU_X			20
# define MENU_Y			20
# define MENU_WIDTH		290
# define MENU_HEIGHT	200
# define MENU_LINE		12
# define MENU_RULES		8

/* State of the settings menu drawn over the world: open or not, and the
** selected row. Sizes and positions above are in units scaled by
** MENU_SCALE. */
typedef struct s_menu {
	bool	open;
	int		row;
}	t_menu;

/* Address of the program's single menu (starts closed). */
t_menu	*menu_self(void);

/* Opens/closes the menu, and swallows keyboard and mouse input while open. */
bool	menu_event(SDL_Event *event);

/* Draws the menu over the current frame, if it's open. */
void	menu_draw(void);

# endif