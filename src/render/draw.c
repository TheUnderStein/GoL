/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 02:30:59 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** Clears the frame to grey. The grey shows around the grid when the grid is
** smaller than the window.
*/
t_error	set_background(void)
{
	if (!SDL_SetRenderDrawColor(*get_renderer(), 100, 100, 100, 255)
		|| !SDL_RenderClear(*get_renderer()))
		return (render_error);
	return (no_error);
}

/*
** Returns the screen position of the first grid line along one axis, given the
** grid's origin and the cell size cs: the last pixel of the first cell that
** starts at or after position 0.
*/
static float	first_gap(float origin, float cs)
{
	float	p;

	p = SDL_fmodf(origin, cs);
	if (p < 0)
		p += cs;
	return (p + cs - 1);
}

/*
** Draws 1-pixel lines between the cells across the whole window, every cell
** size, lined up with the grid drawn at r. The lines are black, or dark grey
** (GAP_GREY) when grey_gaps is on (toggled with G).
*/
static void	draw_gaps(t_event *data, SDL_FRect *r, int out_w, int out_h)
{
	SDL_Renderer	*ren;
	SDL_FRect		line;
	Uint8			grey;
	float			cs;

	ren = *get_renderer();
	cs = data->current_cell_size;
	grey = GAP_GREY;
	if (!data->grey_gaps)
		grey = 0;
	SDL_SetRenderDrawColor(ren, grey, grey, grey, 255);
	line = (SDL_FRect){first_gap(r->x, cs), 0, 1, out_h};
	while (line.x < out_w)
	{
		SDL_RenderFillRect(ren, &line);
		line.x += cs;
	}
	line = (SDL_FRect){0, first_gap(r->y, cs), out_w, 1};
	while (line.y < out_h)
	{
		SDL_RenderFillRect(ren, &line);
		line.y += cs;
	}
}

/*
** Draws the outline of the selection while it's being dragged or waiting to
** be copied. The corners are moved out to the cell borders (the top-left one
** to the start of its cell, the bottom-right one to the end of its cell), so
** the outline goes round exactly the cells Cmd+C will copy. grid is the
** rectangle where the grid texture was drawn, which gives the cell borders.
*/
static void	draw_selection(t_event *data, SDL_FRect *grid)
{
	SDL_Renderer	*ren;
	SDL_FRect		sel;
	SDL_FPoint		a;
	SDL_FPoint		b;
	float			cs;

	if (!data->selecting && !data->has_sel)
		return ;
	ren = *get_renderer();
	cs = data->current_cell_size;
	SDL_RenderCoordinatesFromWindow(ren,
		SDL_min(data->sel_start.x, data->sel_end.x),
		SDL_min(data->sel_start.y, data->sel_end.y), &a.x, &a.y);
	SDL_RenderCoordinatesFromWindow(ren,
		SDL_max(data->sel_start.x, data->sel_end.x),
		SDL_max(data->sel_start.y, data->sel_end.y), &b.x, &b.y);
	sel.x = grid->x + SDL_floorf((a.x - grid->x) / cs) * cs;
	sel.y = grid->y + SDL_floorf((a.y - grid->y) / cs) * cs;
	sel.w = grid->x + (SDL_floorf((b.x - grid->x) / cs) + 1) * cs - sel.x;
	sel.h = grid->y + (SDL_floorf((b.y - grid->y) / cs) + 1) * cs - sel.y;
	SDL_SetRenderDrawColor(ren, 255, 220, 0, 255);
	SDL_RenderRect(ren, &sel);
}

/*
** Draws the cell texture at the current zoom, centred in the window and moved
** by the camera. Draws it 4 times (at its position, then one grid size to the
** left, up, and up-left) so the wrapping grid covers the window without gaps.
** Adds the grid lines from GAP_MIN pixels per cell, then the selection outline
** on top.
*/
void	draw_texture(t_event *data, t_grid *grid, int out_w, int out_h)
{
	SDL_Renderer	*ren;
	SDL_Texture		*tex;
	SDL_FRect		r;

	ren = *get_renderer();
	tex = *get_texture();
	r.w = (float)grid->w * data->current_cell_size;
	r.h = (float)grid->h * data->current_cell_size;
	r.x = SDL_floorf((out_w - r.w) / 2 + wrap_pos(0, data->cam_x, r.w));
	r.y = SDL_floorf((out_h - r.h) / 2 + wrap_pos(0, data->cam_y, r.h));
	SDL_RenderTexture(ren, tex, NULL, &r);
	r.x -= r.w;
	SDL_RenderTexture(ren, tex, NULL, &r);
	r.y -= r.h;
	SDL_RenderTexture(ren, tex, NULL, &r);
	r.x += r.w;
	SDL_RenderTexture(ren, tex, NULL, &r);
	if (data->current_cell_size >= GAP_MIN)
		draw_gaps(data, &r, out_w, out_h);
	draw_selection(data, &r);
}
