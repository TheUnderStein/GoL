/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 18:02:57 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** While paused, sets the cell under the cursor alive (draw mode) or dead (erase
** mode) when the left button is pressed, or held while the mouse moves. Every
** other event is ignored.
*/
void	paint(t_event *data, SDL_Event *event)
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

/*
** Changes the cell size by one pixel per wheel step, between CELL_MIN and
** CELL_MAX, and scales the camera with it so the view stays on the same place.
*/
void	zoom(t_event *data, float wheel)
{
	int	old;

	old = data->current_cell_size;
	if (wheel > 0 && old < CELL_MAX)
		data->current_cell_size++;
	else if (wheel < 0 && old > CELL_MIN)
		data->current_cell_size--;
	else
		return ;
	data->cam_x *= (float)data->current_cell_size / old;
	data->cam_y *= (float)data->current_cell_size / old;
}

/*
** Moves the camera by the mouse's movement while the right button is held.
** Every other event is ignored.
*/
void	drag_camera(t_event *data, SDL_Event *event)
{
	if (event->type != SDL_EVENT_MOUSE_MOTION
		|| !(event->motion.state & SDL_BUTTON_RMASK))
		return ;
	data->cam_x += event->motion.xrel;
	data->cam_y += event->motion.yrel;
}
