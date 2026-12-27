#include "render.h"

/*
** Loads GoL.png from the folder that contains the executable and uses it as the
** window and Dock icon. Does nothing if the file can't be loaded.
*/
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

/*
** Starts SDL's video system, stores the primary display's size in data->width
** and data->height, and opens a resizable window of that size times
** data->ratio, with a VSync'd renderer and the icon. Returns init_error on
** failure.
*/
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
			"GoLL-Paper", (data->width * data->ratio),
			(data->height * data->ratio),
			SDL_WINDOW_RESIZABLE, get_window(), get_renderer()))
		return (SDL_Log("%s", SDL_GetError()), init_error);
	SDL_SetRenderVSync(*get_renderer(), 1);
	set_icon();
	return (no_error);
}

/*
** Creates the w x h streaming texture the cells are drawn into, with nearest-
** neighbour scaling so zoomed cells stay sharp squares. Destroys the previous
** texture first, so it can be called again when the world is rebuilt.
** Returns init_error or render_error on failure.
*/
t_error	texture_init(size_t w, size_t h)
{
	if (*get_texture())
		SDL_DestroyTexture(*get_texture());
	*get_texture() = SDL_CreateTexture(*get_renderer(),
			SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING,
			(int)w, (int)h);
	if (!*get_texture())
		return (init_error);
	if (!SDL_SetTextureScaleMode(*get_texture(), SDL_SCALEMODE_NEAREST))
		return (render_error);
	return (no_error);
}
