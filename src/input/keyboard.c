/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 19:35:30 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "pattern.h"

/*
** Returns the colour after current in the palette, going back to the first one
** after rainbow.
*/
static Uint32	next_colour(Uint32 current)
{
	static const Uint32	palette[] = {PAL_WHITE, PAL_RED, PAL_ORANGE,
		PAL_YELLOW, PAL_GREEN, PAL_CYAN, PAL_BLUE,
		PAL_PURPLE, PAL_PINK, PAL_RAINBOW};
	size_t				count;
	size_t				i;

	count = sizeof(palette) / sizeof(*palette);
	i = 0;
	while (i < count && palette[i] != current)
		i++;
	return (palette[(i + 1) % count]);
}

/*
** Switches win between fullscreen and windowed. Does nothing if win is NULL.
*/
static void	toggle_fullscreen(SDL_Window *win)
{
	if (!win)
		return ;
	SDL_SetWindowFullscreen(win,
		!(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN));
}

/*
** Reacts to a key press: Esc quits, Space plays or pauses, C picks the next
** colour, R restarts, N advances one generation, T switches between draw and
** erase mode, F toggles fullscreen, E clears the grid and G switches the grid
** lines between grey and black. T, F, E and G ignore auto-repeat when the key
** is held. Events that aren't key presses are ignored.
*/
void	handle_key(t_event *data, SDL_Event *event)
{
	SDL_Keycode	key;

	if (event->type != SDL_EVENT_KEY_DOWN)
		return ;
	key = event->key.key;
	if (key == SDLK_ESCAPE)
		data->running = false;
	else if (key == SDLK_SPACE)
		data->pause = !data->pause;
	else if (key == SDLK_C)
		data->colour = next_colour(data->colour);
	else if (key == SDLK_R)
		data->restart = true;
	else if (key == SDLK_N)
		data->next_step = true;
	else if (event->key.repeat)
		return ;
	else if (key == SDLK_T)
		data->erase = !data->erase;
	else if (key == SDLK_F)
		toggle_fullscreen(SDL_GetWindowFromEvent(event));
	else if (key == SDLK_E)
		grid_clear();
	else if (key == SDLK_G)
		data->grey_gaps = !data->grey_gaps;
}

/*
** Pans the camera with W A S D or the arrow keys, at CAM_SPEED pixels per
** second whatever the frame rate. Keys are read by position, so on AZERTY
** keyboards they are Z Q S D. Does nothing while Ctrl or Cmd is held, so
** shortcuts like Ctrl+S don't move the view.
*/
void	move_camera(t_event *data)
{
	static Uint64	last = 0;
	const bool		*keys;
	Uint64			now;
	float			step;

	now = SDL_GetTicks();
	if (!last)
		last = now;
	step = CAM_SPEED * (now - last) / 1000.0f;
	last = now;
	if (SDL_GetModState() & (SDL_KMOD_CTRL | SDL_KMOD_GUI))
		return ;
	keys = SDL_GetKeyboardState(NULL);
	if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])
		data->cam_y += step;
	if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])
		data->cam_y -= step;
	if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])
		data->cam_x += step;
	if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT])
		data->cam_x -= step;
}

/*
** Saves the grid when Ctrl+S (or Cmd+S on a Mac) is pressed: builds a new
** timestamped path in the saves folder and writes every live cell there as
** RLE. Logs where the file went, or why saving failed. Holding the keys down
** doesn't save again.
*/
void	handle_file_keys(SDL_Event *event)
{
	char	path[1024];

	if (event->type != SDL_EVENT_KEY_DOWN || event->key.repeat
		|| event->key.key != SDLK_S
		|| !(event->key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)))
		return ;
	if (save_path(path, sizeof(path)) != no_error
		|| rle_save(path) != no_error)
	{
		SDL_Log("Save failed: the grid is empty or the file can't be written");
		return ;
	}
	SDL_Log("Saved to %s", path);
}
