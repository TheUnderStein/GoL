/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:11:30 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 01:06:26 by adeville         ###   ########.fr       */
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
	int 	running;
	int		restart;
	int		pause;
	t_data	test;
	Uint64	last_step;
	Uint64	now;
	size_t	size;
	size_t	density;
	Uint32  colour;

	if (argc == 3)
	{
		size = atoi(argv[1]);
		density = atoi(argv[2]);
		test.ratio = 1.0;
		if (SDL_init(&test))
			return (1);
		running = 1;
		restart = 0;
		pause = 1;
		if (grid_init(test.width / CELL, test.height / CELL) != no_error)
			return (1);
		srand(time(NULL));
		grid_randomize(size, density);
		colour = PAL_WHITE;
		last_step = SDL_GetTicks();
		while (running)
		{
			now = SDL_GetTicks();
			event_manager(&running, &pause, &colour, &restart);
			if (restart)
			{
				grid_clear();
				grid_randomize(size, density);
				last_step = now;
				restart = 0;
			}
			if (!pause)
			{
				if (SDL_GetTicks() - last_step >= STEP_MS)
				{
					grid_step(now);
					last_step = now;
				}
			}
			set_background();
			render_cells(&colour, now);
		}
	}
	return (render_cleanup(),gc_cleanup(), 0);
}
