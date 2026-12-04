/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 16:32:34 by adeville         ###   ########.fr       */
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
** Draws 1-pixel black lines between the cells across the whole window, every cs
** pixels, lined up with the grid drawn at r.
*/
static void	draw_gaps(SDL_FRect *r, float cs, int out_w, int out_h)
{
	SDL_Renderer	*ren;
	SDL_FRect		line;

	ren = *get_renderer();
	SDL_SetRenderDrawColor(ren, 40, 40, 40, 255);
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
** Draws the cell texture at the current zoom, centred in the window and moved
** by the camera. Draws it 4 times (at its position, then one grid size to the
** left, up, and up-left) so the wrapping grid covers the window without gaps.
** Adds the grid lines from GAP_MIN pixels per cell.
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
		draw_gaps(&r, data->current_cell_size, out_w, out_h);
}
