#include "render.h"

/*
** Writes the pixels of grid row y into row, one per cell, using each cell's
** colour and brightness.
*/
static void	fill_row(t_event *data, Uint32 *row, size_t y, Uint64 now)
{
	t_grid	*grid;
	Uint32	col;
	size_t	x;
	float	b;

	grid = *grid_self();
	x = 0;
	while (x < grid->w)
	{
		b = cell_brightness(grid, y * grid->stride + x, now);
		col = data->colour;
		if (b > 0 && col == PAL_RAINBOW)
			col = rainbow(grid, x, y, now);
		row[x] = shade(col, b);
		x++;
	}
}

/*
** Locks the texture, fills every row from the current generation, and unlocks
** it. Returns render_error if the texture can't be locked.
*/
static t_error	fill_texture(t_event *data, Uint64 now)
{
	t_pixels	tex;
	size_t		y;

	if (!SDL_LockTexture(*get_texture(), NULL, &tex.pixels, &tex.pitch))
		return (render_error);
	y = 0;
	while (y < (*grid_self())->h)
	{
		tex.row = (Uint32 *)((Uint8 *)tex.pixels + y * tex.pitch);
		fill_row(data, tex.row, y, now);
		y++;
	}
	SDL_UnlockTexture(*get_texture());
	return (no_error);
}

/*
** Draws one frame: updates the texture from the grid and draws it at the
** camera's position and zoom. Doesn't show the frame: main does, after the
** menu is drawn on top. Returns render_error if the texture can't be updated.
*/
t_error	render_cells(t_event *data, Uint64 now)
{
	int	out_w;
	int	out_h;

	if (fill_texture(data, now) != no_error)
		return (render_error);
	SDL_GetCurrentRenderOutputSize(*get_renderer(), &out_w, &out_h);
	draw_texture(data, out_w, out_h);
	return (no_error);
}
