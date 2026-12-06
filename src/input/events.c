/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 02:03:47 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "pattern.h"

/*
** Handles every pending SDL event: closing the window, key presses, saving
** with Ctrl+S (Cmd+S on a Mac), drawing with the left button, zooming with the
** wheel, loading an RLE file dropped on the window (the game pauses if it
** loads) and dragging with the right button. Then pans the camera with the
** keys being held.
*/
t_error	event_manager(t_event *data)
{
	SDL_Event	event;

	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
			data->running = false;
		if (!handle_shortcuts(data, &event))
			handle_key(data, &event);
		if (!select_area(data, &event))
			paint(data, &event);
		if (event.type == SDL_EVENT_MOUSE_WHEEL)
			zoom(data, event.wheel.y);
		if (event.type == SDL_EVENT_DROP_FILE
			&& rle_load(event.drop.data) == no_error)
			data->pause = true;
		drag_camera(data, &event);
	}
	move_camera(data);
	return (no_error);
}
