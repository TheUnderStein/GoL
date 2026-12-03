/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:29:08 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 11:15:27 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENT_H
# define EVENT_H

# include "error.h"
# include "dependencies.h"

/*
** Everything the input can change, shared by main, events and render.
** cam_x / cam_y: how far the grid has been dragged with the right mouse
** button, in pixels.
*/
typedef struct s_event_data {
	bool	running;
	bool	pause;
	bool	restart;
	Uint32	colour;
	float	cam_x;
	float	cam_y;
}	t_event;

t_error	event_manager(t_event *data);

#endif