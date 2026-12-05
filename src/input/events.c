/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 13:38:07 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** Handles every pending SDL event: closing the window, key presses, drawing
** with the left button, zooming with the wheel and dragging with the right
** button. Then pans the camera with the keys being held.
*/
t_error	event_manager(t_event *data)
{
	SDL_Event	event;

	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
			data->running = false;
		handle_key(data, &event);
		paint(data, &event);
		if (event.type == SDL_EVENT_MOUSE_WHEEL)
			zoom(data, event.wheel.y);
		drag_camera(data, &event);
	}
	move_camera(data);
	return (no_error);
}
