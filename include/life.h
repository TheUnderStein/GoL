/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   life.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:10:34 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 00:31:20 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIFE_H
# define LIFE_H

# include "dependencies.h"
# include "error.h"

# define DEAD 0
# define ALIVE 1

typedef unsigned char t_cell;



typedef struct s_grid {
	size_t			w;
	size_t			h;
	size_t			stride;
	size_t			max_h;    
	t_cell			*cells;
	t_cell			*next;
	Uint64			*died_at;
}	t_grid;

t_error	grid_init(size_t w, size_t h);
t_cell	*cell(size_t x, size_t y);
t_grid	**grid_self(void);
void	grid_clear(void);
void	grid_swap(void);
void	grid_step(Uint64 now);
void	grid_resize(size_t w, size_t h);
void	grid_randomize(int size, int density);
#endif