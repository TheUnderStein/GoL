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

/*
** Returns the clipboard: the last pattern copied, kept between calls. Its
** size is 0 x 0 until something is copied.
*/
static t_pattern	*clipboard(void)
{
	static t_pattern	clip = {0, 0, NULL};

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

/*
** Turns the selection rectangle (two window positions) into the area of the
** current world (Life grid or Lenia) it covers, written to area. The corner
** with the smaller x and y gives the top-left cell and the other corner the
** bottom-right one, both included. The size is counted modulo the world's
** size, so a selection crossing the edge works: from column W - 2 to column 1,
** the width is 4.
*/
static void	selection_area(t_event *data, t_area *area)
{
	size_t	w;
	size_t	h;
	size_t	x1;
	size_t	y1;

	w = (*grid_self())->w;
	h = (*grid_self())->h;
	if (data->lenia)
	{
		w = (*lenia_self())->w;
		h = (*lenia_self())->h;
	}
	screen_to_cell(data, SDL_min(data->sel_start.x, data->sel_end.x),
			SDL_min(data->sel_start.y, data->sel_end.y), &area->x, &area->y);
	screen_to_cell(data, SDL_max(data->sel_start.x, data->sel_end.x),
			SDL_max(data->sel_start.y, data->sel_end.y), &x1, &y1);
	area->w = (x1 + w - area->x) % w + 1;
	area->h = (y1 + h - area->y) % h + 1;
}

/*
** Copies the finished selection of the current world (Life cells, or Lenia
** values stored as bytes) into the clipboard and hides the rectangle. Does
** nothing if there is no selection. The previous copy is freed first
** (ARENA_CLIPBOARD is cleared), so if the new one can't be made, the clipboard
** is left empty rather than pointing at freed memory.
*/
void	copy_selection(t_event *data)
{
	t_area		area;
	t_pattern	copy;
	t_error		error;

	if (!data->has_sel)
		return ;
	selection_area(data, &area);
	arena_clear(ARENA_CLIPBOARD);
	if (data->lenia)
		error = lenia_from_area(ARENA_CLIPBOARD, area, &copy);
	else
		error = pattern_from_area(ARENA_CLIPBOARD, area, &copy);
	if (error != no_error)
		copy = (t_pattern){0, 0, NULL};
	*clipboard() = copy;
	if (copy.cells)
		SDL_Log("Copied %zu x %zu cells", copy.w, copy.h);
	data->has_sel = false;
}

/*
** Pastes the clipboard into the current world (Life grid or Lenia) with its
** top-left corner on the cell under the mouse, replacing the cells under it.
** The pattern wraps at the world's edges. Does nothing if nothing has been
** copied yet.
*/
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
	if (data->lenia)
		lenia_stamp(clip, cx, cy);
	else
		pattern_stamp(clip, cx, cy);
}