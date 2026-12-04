/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colour.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 18:35:10 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** Converts a hue in degrees (0 to 359) to a fully saturated, full-brightness
** colour as 0xRRGGBB, through 6 linear segments: red, yellow, green, cyan,
** blue, magenta and back to red.
*/
static Uint32	hue_to_rgb(int h)
{
	int	x;

	x = (h % 60) * 255 / 60;
	if (h < 60)
		return (255 << 16 | x << 8);
	if (h < 120)
		return ((255 - x) << 16 | 255 << 8);
	if (h < 180)
		return (255 << 8 | x);
	if (h < 240)
		return ((255 - x) << 8 | 255);
	if (h < 300)
		return (x << 16 | 255);
	return (255 << 16 | (255 - x));
}

/*
** Returns the colour of cell (x, y) in rainbow mode. The hue moves by one
** degree every RAINBOW_SPEED ms and changes across the grid. It goes round
** RAINBOW_CYCLES whole times along each axis, so the colours match up where the
** grid wraps.
*/
Uint32	rainbow(t_grid *grid, size_t x, size_t y, Uint64 now)
{
	// (void)now;
	// (void)grid;
	// t_cell *a_cell = cell(x,y);
	// return hue_to_rgb(a_cell->color);
	return (hue_to_rgb((now / RAINBOW_SPEED
				+ x * 360 * RAINBOW_CYCLES / grid->w
				+ y * 360 * RAINBOW_CYCLES / grid->h) % 360));
}



Uint32 activity(size_t x, size_t y)
{
	t_cell *a_cell = cell(x,y);
	return hue_to_rgb(a_cell->color);
}
/*
** Returns the brightness of cell i, from 0 to 1: 1 if it's alive; if it died
** less than FADE_MS ago, a value fading from FADE_START down to 0; otherwise 0,
** and its death time is reset.
*/
float	cell_brightness(t_grid *grid, size_t i, Uint64 now)
{
	if (grid->cells[i].value == ALIVE)
		return (1.0f);
	if (grid->died_at[i] && now - grid->died_at[i] < FADE_MS)
		return (FADE_START * (1 - (now - grid->died_at[i]) / (float)FADE_MS));
	grid->died_at[i] = 0;
	return (0.0f);
}

/*
** Returns the pixel for colour col at brightness b, each channel being
** multiplied by b. Returns 0 (black) when b is 0 or less.
*/
Uint32	shade(Uint32 col, float b)
{
	if (b <= 0)
		return (0);
	return (0xFF000000 | (Uint32)(RED(col) * b) << 16
		| (Uint32)(GREEN(col) * b) << 8 | (Uint32)(BLUE(col) * b));
}
