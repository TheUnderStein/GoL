#include "menu.h"
#include "render.h"

/*
** Holds the menu. Returns its address, so it can be read and changed. It
** starts closed, with the first row selected.
*/
t_menu  *menu_self(void)
{
	static t_menu   menu = {false, 0};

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
	return (m->open && is_input(event->type));
}

/*
** Draws the open menu over the frame: a translucent black panel with the
** title and the key help, in SDL's built-in 8 x 8 font, everything scaled by
** MENU_SCALE. Puts the render scale back to 1 afterwards so the world isn't
** affected. Called after the world is drawn and before the frame is shown.
** Does nothing while the menu is closed.
*/
void	menu_draw(void)
{
	SDL_Renderer	*r;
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
	y = MENU_Y + MENU_HEIGHT - 16;
	SDL_RenderDebugText(r, MENU_X + 8, y, "M / Tab / Esc: close");
	SDL_SetRenderScale(r, 1, 1);


}