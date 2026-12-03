/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:33 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 11:16:30 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dependencies.h"
#include "render.h"
#include "error.h"
#include "life.h"
#include "event.h"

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

t_error	event_manager(t_event *data)
{
	SDL_Event	event;

	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
			data->running = false;
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
			data->running = false;
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_SPACE)
			data->pause = !data->pause;
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_C)
			data->colour = next_colour(data->colour);
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_R)
			data->restart = true;
		if (event.type == SDL_EVENT_MOUSE_MOTION
			&& (event.motion.state & SDL_BUTTON_RMASK))
		{
			data->cam_x += event.motion.xrel;
			data->cam_y += event.motion.yrel;
		}
	}
	return (no_error);
}