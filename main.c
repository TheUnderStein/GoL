/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:11:30 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 23:40:15 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <SDL3/SDL_main.h>
#include "dependencies.h"
#include "gc.h"
#include "life.h"
#include "render.h"


int	main(int argc, char **argv)
{
	int w;
	int	h;
	int i;

	if (argc == 3)
	{
		w = atoi(argv[1]);
		h = atoi(argv[2]);
		i = 1;
		if (w <= 0 || h <= 0 || grid_init(w, h) != no_error)
			return (1);
		srand(time(NULL));
		grid_randomize(30);
		while (i)
		{
			render();
			grid_step();
			usleep(100000);
			i++;
		}
	}
	return (gc_cleanup(), 0);
}
