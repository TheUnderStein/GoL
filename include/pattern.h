/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:40:32 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 19:25:06 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PATTERN_H
# define PATTERN_H

# include "dependencies.h"
# include "parser.h"
# include "life.h"
# include "arena.h"


typedef struct s_pattern {
	size_t  w;
	size_t  h;
	t_cell  *cells;
}   t_pattern;

typedef struct s_area {
	size_t  x;
	size_t  y;
	size_t  w;
	size_t  h;
}   t_area;


/* Copies the area rectangle of the grid into out (wraps at the edges). */
t_error pattern_from_area(t_arena id, t_area area, t_pattern *out);

/* Copies the smallest rectangle around every live cell into out. */
t_error pattern_from_live(t_arena id, t_pattern *out);

/* Writes p into the grid at (x, y), replacing the cells under it. */
void    pattern_stamp(t_pattern *p, size_t x, size_t y);

/* Saves every live cell to path as RLE; not_found_error if grid is empty. */
t_error	rle_save(const char *path);

/* Builds a new timestamped save path (in the prefs folder) into buffer. */
t_error	save_path(char *buffer, size_t size);

/* Replaces the grid with the RLE file at path, centred; takes its rule too. */
t_error rle_load(const char *path);


#endif