/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:21:19 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 00:36:53 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dependencies.h"
#include "parser.h"
#include "render.h"
#include "error.h"
#include "life.h"
#include "gc.h"


static SDL_Window	**get_window(void)
{
	static SDL_Window	*window = NULL;

	return (&window);
}

static SDL_Renderer	**get_renderer(void)
{
	static SDL_Renderer	*renderer = NULL;

	return (&renderer);
}

static SDL_Texture	**get_texture(void)
{
	static SDL_Texture	*texture = NULL;

	return (&texture);
}
t_error texture_init(size_t w, size_t h)
{
	*get_texture() = SDL_CreateTexture(*get_renderer(), SDL_PIXELFORMAT_XRGB8888,
		SDL_TEXTUREACCESS_STREAMING, (int)w, (int)h);
	if (!*get_texture())
		return (init_error);
	if (!SDL_SetTextureScaleMode(*get_texture(), SDL_SCALEMODE_NEAREST))
		return (render_error);
	// if (!SDL_SetTextureBlendMode(*get_texture(), SDL_BLENDMODE_BLEND))
		// return (render_error);
	return (no_error);
}

static void	set_icon(void)
{
	SDL_Surface	*icon;
	char		path[1024];

	SDL_snprintf(path, sizeof(path), "%sGoL.png", SDL_GetBasePath());
	icon = SDL_LoadPNG(path);
	if (!icon)
		return ;
	SDL_SetWindowIcon(*get_window(), icon);
	SDL_DestroySurface(icon);
}

t_error	SDL_init(t_data *data)
{
	SDL_DisplayID			id;
	const SDL_DisplayMode	*mode;

	SDL_SetHint(SDL_HINT_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR, "0");
	if (!SDL_Init(SDL_INIT_VIDEO))
		return (init_error);

	id = SDL_GetPrimaryDisplay();
	mode = SDL_GetDesktopDisplayMode(id);
	if (!mode)
		return (init_error);
	data->width = mode->w;
	data->height = mode->h;
	if (!SDL_CreateWindowAndRenderer(
		"Game of Life", (data->width * data->ratio), (data->height * data->ratio),
		SDL_WINDOW_RESIZABLE, get_window(), get_renderer()))
		return (SDL_Log("%s", SDL_GetError()), init_error);
	SDL_SetRenderVSync(*get_renderer(), 1);
	set_icon();
	return (no_error);
}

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
** Position of a cell along one axis, moved by the camera and wrapped
** around the grid's size in pixels, since the grid has no edges.
*/
static float	wrap_pos(float pos, float cam, float size)
{
	pos = SDL_fmodf(pos + cam, size);
	if (pos < 0)
		pos += size;
	return (pos);
}

t_error	set_background(void)
{
	if (!SDL_SetRenderDrawColor(*get_renderer(), 100, 100, 100, 255)
								|| !SDL_RenderClear(*get_renderer()))
		return (render_error);
	return (no_error);
}

static float	first_gap(float origin, float cs)
{
	float	p;

	p = SDL_fmodf(origin, cs);
	if (p < 0)
		p += cs;
	return (p + cs - 1);
}

static size_t	wrap_index(float v, size_t n)
{
	long	i;

	i = (long)v % (long)n;
	if (i < 0)
		i += n;
	return ((size_t)i);
}

static void	draw_gaps(SDL_FRect *r, float cs, int out_w, int out_h)
{
	SDL_Renderer	*ren;
	SDL_FRect		line;

	ren = *get_renderer();
	SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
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

static void	draw_texture(t_event *data, t_grid *grid, int out_w, int out_h)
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

bool	screen_to_cell(t_event *data, float mx, float my, size_t *cx, size_t *cy)
{
	t_grid	*grid;
	int		out_w;
	int		out_h;
	float	ox;
	float	oy;

	grid = *grid_self();
	SDL_RenderCoordinatesFromWindow(*get_renderer(), mx, my, &mx, &my);
	SDL_GetCurrentRenderOutputSize(*get_renderer(), &out_w, &out_h);
	ox = SDL_floorf((out_w - (float)grid->w * data->current_cell_size) / 2
					 + wrap_pos(0, data->cam_x, (float)grid->w * data->current_cell_size));
	oy = SDL_floorf((out_h - (float)grid->h * data->current_cell_size) / 2
					 + wrap_pos(0, data->cam_y, (float)grid->h * data->current_cell_size));
	*cx = wrap_index(SDL_floorf((mx - ox) / data->current_cell_size), grid->w);
	*cy = wrap_index(SDL_floorf((my - oy) / data->current_cell_size), grid->h);
	return (true);
}

t_error	render_cells(t_event *data, Uint64 now)
{
	t_grid			*grid;
	SDL_Renderer	*ren;
	t_pixels		texture;
	Uint32			col;
	size_t			x;
	size_t			y;
	size_t			i;
	int				out_w;
	int				out_h;
	float			b;

	grid = *grid_self();
	ren =  *get_renderer();
	SDL_GetCurrentRenderOutputSize(ren, &out_w, &out_h);
	if (!SDL_LockTexture(*get_texture(), NULL, &texture.pixels, &texture.pitch))
		return (render_error);
	y = 0;
	while (y < grid->h)
	{
		texture.row = (Uint32*)((Uint8 *)texture.pixels + y * texture.pitch);
		x = 0;
		while (x < grid->w)
		{
			
			i = y *grid->stride + x;
			if (grid->cells[i] == ALIVE)
				b = 1.0f;
			else if (grid->died_at[i] && now - grid->died_at[i] < FADE_MS)
				// b = 0.0f;
				b = FADE_START * (1 - (now - grid->died_at[i]) / (float)FADE_MS);
			else
			{
				grid->died_at[i] = 0;
				b = 0;
			}
			if (b > 0)
			{
				col = data->colour;
				if (col == PAL_RAINBOW)
					col = hue_to_rgb((now / RAINBOW_SPEED
						+ x * 360 * RAINBOW_CYCLES / grid->w
						+ y * 360 * RAINBOW_CYCLES / grid->h) % 360);
				texture.row[x] = (Uint32)(255 << 24) | (Uint32)(RED(col) * b) << 16 | (Uint32)(GREEN(col) * b) << 8 | (Uint32)(BLUE(col) * b);
			}
			else
				texture.row[x] = 0;
			x++;
		}
		y++;
	}
	SDL_UnlockTexture(*get_texture());
	draw_texture(data, grid, out_w, out_h);
	SDL_RenderPresent(ren);
	return (no_error);
}

void	render_cleanup(void)
{
	if (*get_texture())
		SDL_DestroyTexture(*get_texture());
	if (*get_renderer())
		SDL_DestroyRenderer(*get_renderer());
	if (*get_window())
		SDL_DestroyWindow(*get_window());
	*get_renderer() = NULL;
	*get_window() = NULL;
	*get_texture() = NULL;
	SDL_Quit();
}