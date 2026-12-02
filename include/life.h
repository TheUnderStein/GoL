/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   life.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:10:34 by adeville          #+#    #+#             */
/*   Updated: 2026/12/02 21:28:33 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIFE_H
# define LIFE_H

# include "dependencies.h"
# include "error.h"

# define DEAD 0
# define ALIVE 10

typedef unsigned char t_cell;



typedef struct s_grid {
	size_t			w;
	size_t			h;
	size_t			stride;
	size_t			max_h;    
	t_cell			*cells;
	t_cell			*next;
}	t_grid;

t_error	grid_init(size_t w, size_t h);
t_cell	*cell(size_t x, size_t y);
t_grid	**grid_self(void);
void	grid_clear(void);
void	grid_swap(void);
void	grid_step(void);
void	grid_resize(size_t w, size_t h);
void	grid_randomize(int size, int density);
#endif