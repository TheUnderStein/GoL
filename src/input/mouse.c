/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 13:38:15 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** Turns drawing on or off. A left click starts it, unless it is at y <= 0: on
** macOS, a click on the title bar (to move the window) comes as a left click
** at y = 0. Releasing the left button, losing focus, or the window being moved
** or resized stops it.
*/
static void	update_painting(t_event *data, SDL_Event *event)
{
	if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event->button.button == SDL_BUTTON_LEFT && event->button.y > 0)
		data->painting = true;
	else if ((event->type == SDL_EVENT_MOUSE_BUTTON_UP
			&& event->button.button == SDL_BUTTON_LEFT)
		|| event->type == SDL_EVENT_WINDOW_FOCUS_LOST
		|| event->type == SDL_EVENT_WINDOW_MOVED
		|| event->type == SDL_EVENT_WINDOW_RESIZED)
		data->painting = false;
}

/*
** Draws or erases cells with the left button while paused, as long as drawing
** is on (see update_painting). The button state that SDL reports with motion
** isn't used: on macOS it is also set while the window is dragged by its title
** bar, which would draw cells. In Life, works only while paused: cells become
** alive in draw mode and dead in erase mode. In Lenia, also works while
** playing, and paints with the round brush (see lenia_brush).
*/
void	paint(t_event *data, SDL_Event *event)
{
	float	x;
	float	y;
	size_t	cx;
	size_t	cy;

	update_painting(data, event);
	if (!data->painting || (event->type != SDL_EVENT_MOUSE_BUTTON_DOWN
			&& event->type != SDL_EVENT_MOUSE_MOTION))
		return ;
	x = event->motion.x;
	y = event->motion.y;
	if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		x = event->button.x;
		y = event->button.y;
	}
	if ((!data->pause && !data->lenia)
		|| !screen_to_cell(data, x, y, &cx, &cy))
		return ;
	if (data->lenia)
		lenia_brush(cx, cy, data->erase);
	else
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
