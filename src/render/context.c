/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   context.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:00:00 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 12:00:00 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

/*
** Holds the SDL window. Returns the address of the pointer to it, so SDL_init
** can set it and other files can use it.
*/
SDL_Window	**get_window(void)
{
	static SDL_Window	*window = NULL;

	return (&window);
}

/*
** Holds the SDL renderer. Returns the address of the pointer to it, so SDL_init
** can set it and other files can use it.
*/
SDL_Renderer	**get_renderer(void)
{
	static SDL_Renderer	*renderer = NULL;

	return (&renderer);
}

/*
** Holds the streaming texture the cells are drawn into, one pixel per cell.
** Returns the address of the pointer to it.
*/
SDL_Texture	**get_texture(void)
{
	static SDL_Texture	*texture = NULL;

	return (&texture);
}

/*
** Destroys the texture, the renderer and the window if they exist, resets their
** pointers and shuts SDL down. Safe to call even if setup stopped halfway.
*/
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
