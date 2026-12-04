/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:04:33 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 00:13:40 by adeville         ###   ########.fr       */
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

static void	paint(t_event *data, SDL_Event *event)
{
	float	x;
	float	y;
	size_t	cx;
	size_t	cy;

	if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event->button.button == SDL_BUTTON_LEFT)
	{
		x = event->button.x;
		y = event->button.y;
	}
	else if (event->type == SDL_EVENT_MOUSE_MOTION
		&& (event->motion.state & SDL_BUTTON_LMASK))
	{
		x = event->motion.x;
		y = event->motion.y;
	}
	else
		return ;
	if (data->pause && screen_to_cell(data, x, y, &cx, &cy))
		set_cell(cx, cy, data->erase ? DEAD : ALIVE, SDL_GetTicks());
}

static void move_camera(t_event *data)
{
	static Uint64 last = 0;
	const bool	*keys;
	Uint64		now;
	float		step;

	now = SDL_GetTicks();
	if (!last)
		last = now;
	step = CAM_SPEED * (now - last) / 1000.0f;
	last = now;
	keys = SDL_GetKeyboardState(NULL);
	if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])
		data->cam_y += step;
	if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])
		data->cam_y -= step;
	if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])
		data->cam_x += step;
	if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT])
		data->cam_x -= step;

}

static void	toggle_fullscreen(SDL_Window *win)
{
	if (!win)
		return ;
	SDL_SetWindowFullscreen(win,
		!(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN));
}

t_error	event_manager(t_event *data)
{
	SDL_Event	event;
	int			old;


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
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_T
				&& !event.key.repeat)
			data->erase = !data->erase;
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_F
			&& !event.key.repeat)
			toggle_fullscreen(SDL_GetWindowFromEvent(&event));
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_E
			&& !event.key.repeat)
			grid_clear();
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_N)
			data->next_step = true;
		paint(data, &event);
		if (event.type == SDL_EVENT_MOUSE_WHEEL)
		{
			old = data->current_cell_size;
			if (event.wheel.y > 0 && data->current_cell_size < CELL_MAX)
			{
				
				data->current_cell_size++;
				data->cam_x *= (float)data->current_cell_size / old;
				data->cam_y *= (float)data->current_cell_size / old;
			}
			else if (event.wheel.y < 0 && data->current_cell_size > CELL_MIN)
			{
				data->current_cell_size--;
				data->cam_x *= (float)data->current_cell_size / old;
				data->cam_y *= (float)data->current_cell_size / old;
			}
		}
		if (event.type == SDL_EVENT_MOUSE_MOTION
			&& (event.motion.state & SDL_BUTTON_RMASK))
		{
			data->cam_x += event.motion.xrel;
			data->cam_y += event.motion.yrel;
		}
	}
	move_camera(data);
	return (no_error);
}