/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clipboard.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 01:08:21 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 01:21:50 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"
#include "render.h"

bool	select_area(t_event *data, SDL_Event *event)
{
	if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN
			&& event->button.button == SDL_BUTTON_LEFT
			&& (SDL_GetModState() & SDL_KMOD_SHIFT))
	{
		data->selecting = true;
		data->has_sel = false;
		data->start = (SDL_FPoint){event->button.x, event->button.y};
		data->end = data->sel_start;
		return (true);
	}
	if (!data->selecting)
		return (false);
	if (event->type == SDL_EVENT_MOUSE_MOTION)
		data->sel_end = (SDL_FPoint){event->motion.x, event->motion.y};
	else if (event->type == SDL_EVENT_MOUSE_BUTTON_UP
				&& event->button.button == SDL_BUTTON_LEFT)
	{
		data->selecting = false;
		data->has_sel = true;
	}
	return (event->type == SDL_EVENT_MOUSE_MOTION
				|| event->type == SDL_EVENT_MOUSE_BUTTON_UP);
}