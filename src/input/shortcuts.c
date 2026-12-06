/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shortcuts.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 01:52:52 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 02:06:06 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"
#include "render.h"

static void	save_grid(void)
{
	char	path[1024];

	if (save_path(path, sizeof(path)) != no_error
			|| rle_save(path) != no_error)
	{
		SDL_Log("Save failed: the grid is empty or the file can't be written");
		return ;
	}
	SDL_Log("Saved to %s", path);
}

bool	handle_shortcuts(t_event *data, SDL_Event *event)
{
	if (event->type != SDL_EVENT_KEY_DOWN
			|| !(event->key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)))
		return (false);
	if (event->key.repeat)
		return (true);
	if (event->key.key == SDLK_S)
		save_grid();
	else if (event->key.key == SDLK_C)
		copy_selection(data);
	else if (event->key.key == SDLK_V)
		paste_at_mouse(data);
	return (true);
}