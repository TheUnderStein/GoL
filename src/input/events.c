/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:33 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 22:37:44 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dependencies.h"
#include "render.h"
#include "error.h"
#include "life.h"

static Uint32	next_colour(Uint32 current)
{
	static const Uint32	palette[] = {PAL_WHITE, PAL_RED, PAL_ORANGE,
		PAL_YELLOW, PAL_GREEN, PAL_CYAN, PAL_BLUE, PAL_PURPLE, PAL_PINK};
	size_t				count;
	size_t				i;

	count = sizeof(palette) / sizeof(*palette);
	i = 0;
	while (i < count && palette[i] != current)
		i++;
	return (palette[(i + 1) % count]);
}

t_error	event_manager(int *running, int *pause, Uint32 *colour)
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
		
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_C)
			*colour = next_colour(*colour);
	}
	return (no_error);
}