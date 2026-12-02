/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:33 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 21:17:21 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dependencies.h"
#include "render.h"
#include "error.h"
#include "life.h"


t_error	event_manager(int *running, int *pause)
{
	SDL_Event	event;

	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
			*running = 0;
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
			*running = 0;
		if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
			grid_resize(event.window.data1 / CELL, event.window.data2 / CELL);
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_SPACE)
			*pause = !*pause;
	}
	return (no_error);
}