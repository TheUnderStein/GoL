/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   life.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:10:34 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 02:29:57 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIFE_H
# define LIFE_H

# include "dependencies.h"
# include "error.h"

# define DEAD 0
# define ALIVE 1
# define DEFAULT_BIRTH		(1 << 3)
# define DEFAULT_SURVIVE	((1 << 2) | (1 << 3))

typedef unsigned char t_cell;



typedef struct s_grid {
	size_t			w;
	size_t			h;
	size_t			stride;
	size_t			max_h;    
	Uint64			*died_at;
	Uint16			birth;
	Uint16			survive;
	t_cell			*cells;
	t_cell			*next;
}	t_grid;

/* Allocates the w x h grid with its B/S rule masks; all cells dead. */
t_error	grid_init(size_t w, size_t h, Uint16 birth, Uint16 survive);

/* Pointer to the cell at (x, y), without bounds check. */
t_cell	*cell(size_t x, size_t y);

/* Address of the pointer to the program's single grid. */
t_grid	**grid_self(void);

/* Kills every cell at once, without fading. */
void	grid_clear(void);

/* Makes the next generation the current one. */
void	grid_swap(void);

/* Computes one generation; cells that die fade from now. */
void	grid_step(Uint64 now);

/* Changes the used grid size, capped at the allocated size. */
void	grid_resize(size_t w, size_t h);

/* Fills a centred size x size square, density% alive. */
void	grid_randomize(int size, int density);

/* Flips the cell at (x, y) between alive and dead. */
void	toggle_cell(size_t x, size_t y, Uint64 now);

/* Sets the cell at (x, y) to state; a killed cell fades out. */
void	set_cell(size_t x, size_t y, t_cell state, Uint64 now);
#endif