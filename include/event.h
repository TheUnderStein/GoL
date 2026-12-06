/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:29:08 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 02:04:24 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENT_H
# define EVENT_H

# include "error.h"
# include "dependencies.h"

# define CAM_SPEED 600

typedef struct s_event_data {
	bool		running;
	bool		pause;
	bool		restart;
	bool		next_step;
	bool		erase;
	bool		painting;
	bool		grey_gaps;
	bool		selecting;
	bool		has_sel;
	SDL_FPoint	sel_start;
	SDL_FPoint	sel_end;
	int			current_cell_size;
	Uint32		colour;
	float		cam_x;
	float		cam_y;
	bool		lenia;
}	t_event;

/* Handles every pending event (keys, mouse, dropped files), then pans. */
t_error	event_manager(t_event *data);

/* Reacts to one key press (Esc, Space, C, R, N, T, F, E, G). */
void	handle_key(t_event *data, SDL_Event *event);

/* Pans the camera with W A S D or the arrow keys. */
void	move_camera(t_event *data);

/* Ctrl/Cmd + S, C, V. True for any key pressed with Ctrl or Cmd. */
bool	handle_shortcuts(t_event *data, SDL_Event *event);

/* While paused, draws or erases cells under the left button. */
void	paint(t_event *data, SDL_Event *event);

/* Zooms in or out by one pixel per wheel step. */
void	zoom(t_event *data, float wheel);

/* Moves the camera while the right button is held. */
void	drag_camera(t_event *data, SDL_Event *event);

/* Shift + left drag: selection rectangle. True if the event was used. */
bool	select_area(t_event *data, SDL_Event *event);

/* Cmd+C: copies the selection into the clipboard and hides it. */
void	copy_selection(t_event *data);

/* Cmd+V: pastes the clipboard at the cell under the mouse. */
void	paste_at_mouse(t_event *data);

#endif