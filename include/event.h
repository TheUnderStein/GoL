/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:29:08 by adeville          #+#    #+#             */
/*   Updated: 2026/12/04 00:02:04 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENT_H
# define EVENT_H

# include "error.h"
# include "dependencies.h"

# define CAM_SPEED 600

typedef struct s_event_data {
	bool	running;
	bool	pause;
	bool	restart;
	bool	next_step;
    bool    erase;
	int		current_cell_size;
	Uint32	colour;
	float	cam_x;
	float	cam_y;
}	t_event;

t_error	event_manager(t_event *data);

#endif