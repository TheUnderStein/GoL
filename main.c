/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:11:30 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 19:36:33 by adeville         ###   ########.fr       */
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
	int running;
	t_data test;
	
	(void)argv;
	if (argc == 1)
	{
		test.ratio = 0.2;
		if (SDL_init(&test))
			return (1);
		running = 1;
		if (grid_init(test.width / CELL, test.height / CELL) != no_error)
			return (1);
		srand(time(NULL));
		grid_randomize(30);
		while (running)
		{
			event_manager(&running);
			set_background();
			render_cells();
			grid_step();
			SDL_Delay(100);
		}
	}
	return (render_cleanup(),gc_cleanup(), 0);
}
