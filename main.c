/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:11:30 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 01:07:45 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <SDL3/SDL_main.h>
#include "dependencies.h"
#include "gc.h"
#include "life.h"
#include "render.h"
#include "parser.h"
#include "event.h"

/*
** Returns the input state the game starts with: running, paused, in draw mode,
** zoomed fully out (CELL_MIN pixels per cell), white cells, black grid lines
** and the camera at the centre of the grid.
*/
static t_event	event_init(void)
{
	return ((t_event){
		.running 			= true,
		.pause				= true,
		.restart			= false,
		.next_step			= false,
		.erase				= false,
		.painting			= false,
		.grey_gaps			= false,
		.selecting			= false,
		.has_sel			= false,
		.sel_start			= {0,0},
		.sel_end			= {0,0},
		.current_cell_size	= CELL_MIN,
		.colour 			= PAL_WHITE,
		.cam_x				= 0,
		.cam_y				= 0
	});
}

/*
** Opens the window, then creates the grid and its texture with one cell for
** every CELL_MIN x CELL_MIN pixels of the screen. Seeds the random generator
** and places the first random square. Returns the first error met, or no_error.
*/
static t_error	game_init(t_data *cfg)
{
	size_t	w;
	size_t	h;

	if (SDL_init(cfg) != no_error)
		return (init_error);
	w = cfg->width / CELL_MIN;
	h = cfg->height / CELL_MIN;
	if (grid_init(w, h, cfg->birth, cfg->survive) != no_error)
		return (alloc_error);
	if (texture_init(w, h) != no_error)
		return (init_error);
	srand(time(NULL));
	grid_randomize(cfg->size, cfg->density);
	return (no_error);
}

/*
** Advances the simulation for this frame. Handles, in order: a restart asked
** with R (new random square), a single step asked with N while paused, and
** normal stepping while playing, at most one generation every STEP_MS.
** last_step holds the time of the last generation.
*/
static void	game_update(t_event *ev, t_data *cfg, Uint64 *last_step,
				Uint64 now)
{
	if (ev->restart)
	{
		grid_clear();
		grid_randomize(cfg->size, cfg->density);
		*last_step = now;
		ev->restart = false;
	}
	if (ev->pause && ev->next_step && now - *last_step >= STEP_MS)
	{
		grid_step(now);
		*last_step += STEP_MS;
		ev->next_step = false;
	}
	if (!ev->pause && now - *last_step >= STEP_MS)
	{
		grid_step(now);
		*last_step = now;
	}
}

/*
** Entry point: ./gol [rule] <size> <density>, the rule defaulting to B3/S23.
** Returns 1 without opening a window if the arguments are wrong. Runs the loop
** (events, update, draw) until the window is closed or Esc is pressed, then
** frees everything.
*/
int	main(int argc, char **argv)
{
	t_event	ev;
	t_data	cfg;
	Uint64	last_step;
	Uint64	now;

	if (parse_args(argc, argv, &cfg) != no_error)
		return (1);
	ev = event_init();
	if (game_init(&cfg) != no_error)
		return (render_cleanup(), gc_cleanup(), 1);
	last_step = SDL_GetTicks();
	while (ev.running)
	{
		now = SDL_GetTicks();
		event_manager(&ev);
		game_update(&ev, &cfg, &last_step, now);
		set_background();
		render_cells(&ev, now);
	}
	return (render_cleanup(), gc_cleanup(), 0);
}
