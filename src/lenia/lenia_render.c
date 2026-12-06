/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lenia_render.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:15:24 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 18:35:02 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lenia.h"
#include "render.h"

/*
** Returns the pixel for a Lenia cell of value v (0 to 1): the current colour
** at brightness v. In rainbow mode the colour depends on the value too, from
** blue for low values to red for high ones.
*/
static Uint32	lenia_pixel(Uint32 colour, float v)
{
	if (colour == PAL_RAINBOW)
		colour = hue_to_rgb((int)((1 - v) * 240));
	return (shade(colour, v));
}

/*
** Copies every Lenia cell into the texture, one pixel per cell. Returns
** render_error if the texture can't be locked.
*/
static t_error	lenia_fill(t_event *data, t_lenia *lenia)
{
	t_pixels	texture;
	size_t		x;
	size_t		y;

	if (!SDL_LockTexture(*get_texture(), NULL, &texture.pixels, &texture.pitch))
		return (render_error);
	y = 0;
	while (y < lenia->h)
	{
		texture.row = (Uint32 *)((Uint8 *)texture.pixels + y * texture.pitch);
		x = 0;
		while (x < lenia->w)
		{
			texture.row[x] = lenia_pixel(data->colour,
					lenia->cells[y * lenia->w + x]);
			x++;
		}
		y++;
	}
	SDL_UnlockTexture(*get_texture());
	return (no_error);
}

/*
** Draws one Lenia frame: updates the texture, clears the frame, draws the
** world at the camera's position and zoom (smoothed by the linear scale mode
** set at start), and shows it. Returns render_error if the texture can't be
** updated.
*/
t_error	lenia_render(t_event *data)
{
	int	out_w;
	int	out_h;

	if (lenia_fill(data, *lenia_self()) != no_error)
		return (render_error);
	SDL_GetCurrentRenderOutputSize(*get_renderer(), &out_w, &out_h);
	set_background();
	draw_texture(data, out_w, out_h);
	SDL_RenderPresent(*get_renderer());
	return (no_error);
}

t_error	lenia_setup(t_data *cfg)
{
	size_t	w;
	size_t	h;

	w = cfg->width / LENIA_SCALE;
	h = cfg->height / LENIA_SCALE;
	if (lenia_init(w, h) != no_error)
		return (alloc_error);
	if (texture_init(w, h) != no_error
			|| !SDL_SetTextureScaleMode(*get_texture(), SDL_SCALEMODE_LINEAR))
		return (init_error);
	lenia_randomize(cfg->size, cfg->density);
	return (no_error);
}