/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:11:30 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 22:35:56 by adeville         ###   ########.fr       */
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
	int		pause;
	t_data	test;
	Uint64	last_step;
	size_t	size;
	size_t	density;
	Uint32  colour;

	if (argc == 3)
	{
		size = atoi(argv[1]);
		density = atoi(argv[2]);
		test.ratio = 0.8;
		if (SDL_init(&test))
			return (1);
		running = 1;
		pause = 0;
		if (grid_init(test.width / CELL, test.height / CELL) != no_error)
			return (1);
		grid_resize(test.width * test.ratio / CELL,
			test.height * test.ratio / CELL);
		srand(time(NULL));
		grid_randomize(size, density);
		colour = PAL_WHITE;
		last_step = SDL_GetTicks();
		while (running)
		{
			event_manager(&running, &pause, &colour);
			if (!pause)
			{
				if (SDL_GetTicks() - last_step >= STEP_MS)
				{
					grid_step();
					last_step = SDL_GetTicks();
				}
			}
			set_background();
			render_cells(&colour);
		}
	}
	return (render_cleanup(),gc_cleanup(), 0);
}
