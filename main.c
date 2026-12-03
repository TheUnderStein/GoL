/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:11:30 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 00:02:19 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <SDL3/SDL_main.h>
#include "dependencies.h"
#include "gc.h"
#include "life.h"
#include "render.h"
#include "parser.h"
#include "event.h"


int	main(int argc, char **argv)
{
	t_event	event_data;
	t_data	test;
	Uint64	last_step;
	Uint64	now;
	size_t	size;
	size_t	density;

	if (argc == 3)
	{
		size = atoi(argv[1]);
		density = atoi(argv[2]);
		test.ratio = 1.0;
		if (SDL_init(&test))
			return (1);
		event_data = (t_event){
			.running = true,
			.pause = true,
			.restart = false,
			.next_step = false,
			.erase = false,
			.current_cell_size = CELL_MIN,
			.colour = PAL_WHITE,
			.cam_x = 0,
			.cam_y = 0
		};
		if (grid_init(test.width / CELL_MIN, test.height / CELL_MIN) != no_error)
			return (1);
		if (texture_init(test.width / CELL_MIN, test.height / CELL_MIN) != no_error)
			return (1);
		srand(time(NULL));
		grid_randomize(size, density);
		last_step = SDL_GetTicks();
		while (event_data.running)
		{
			now = SDL_GetTicks();
			event_manager(&event_data);
			if (event_data.restart)
			{
				grid_clear();
				grid_randomize(size, density);
				last_step = now;
				event_data.restart = false;
			}
			
			while (event_data.pause && event_data.next_step && (SDL_GetTicks() - last_step >= STEP_MS))
			{
				grid_step(now);
				last_step += STEP_MS;
				event_data.next_step = false;
			}
			if (!event_data.pause)
			{
				if (SDL_GetTicks() - last_step >= STEP_MS)
				{
					grid_step(now);
					last_step = now;
				}
			}
			set_background();
			render_cells(&event_data, now);
		}
	}
	return (render_cleanup(),gc_cleanup(), 0);
}
