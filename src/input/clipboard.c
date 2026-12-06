/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clipboard.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 01:08:21 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 02:05:50 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"
#include "render.h"

static t_pattern *clipboard(void)
{
	static t_pattern clip = {0, 0, NULL};

	return (&clip);
}

/*
** Handles the selection rectangle. A left click hides the current selection
** without drawing; with Shift held it also starts a new one at the cursor.
** Moving the mouse stretches it, and releasing the button finishes it (it
** stays shown until it's copied). Positions are kept in window coordinates.
** Returns true if the event was used for the selection, so that paint doesn't
** draw cells at the same time.
*/
bool	select_area(t_event *data, SDL_Event *event)
{
	bool	had_sel;

	if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event->button.button == SDL_BUTTON_LEFT)
	{
		had_sel = data->has_sel;
		data->has_sel = false;
		data->selecting = (SDL_GetModState() & SDL_KMOD_SHIFT) != 0;
		data->sel_start = (SDL_FPoint){event->button.x, event->button.y};
		data->sel_end = data->sel_start;
		return (data->selecting || had_sel);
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

static void	selection_area(t_event *data, t_area *area)
{
	t_grid	*grid;
	size_t	x1;
	size_t	y1;

	grid = *grid_self();
	screen_to_cell(data, SDL_min(data->sel_start.x, data->sel_end.x),
			SDL_min(data->sel_start.y, data->sel_end.y), &area->x, &area->y);
	screen_to_cell(data, SDL_max(data->sel_start.x, data->sel_end.x),
			SDL_max(data->sel_start.y, data->sel_end.y), &x1, &y1);
	area->w = (x1 + grid->w - area->x) % grid->w + 1;
	area->h = (y1 + grid->h - area->y) % grid->h + 1;
}

void	copy_selection(t_event *data)
{
	t_area		area;
	t_pattern	copy;
	
	if (!data->has_sel)
		return ;
	selection_area(data, &area);
	if (pattern_from_area(area, &copy) == no_error)
	{
		*clipboard() = copy;
		SDL_Log("Copied %zu x %zu cells", copy.w, copy.h);
	}
	data->has_sel = false;
}

void	paste_at_mouse(t_event *data)
{
	t_pattern	*clip;
	float		mx;
	float		my;
	size_t		cx;
	size_t		cy;

	clip = clipboard();
	if (!clip->cells)
		return ;
	SDL_GetMouseState(&mx, &my);
	screen_to_cell(data, mx, my, &cx, &cy);
	pattern_stamp(clip, cx, cy);
}