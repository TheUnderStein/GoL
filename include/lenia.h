/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lenia.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:13:37 by adeville          #+#    #+#             */
/*   Updated: 2026/12/06 20:19:22 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LENIA_H
# define LENIA_H

# include "dependencies.h"
# include "error.h"
# include "gc.h"

# define LENIA_SCALE	4
# define LENIA_R		16
# define LENIA_MS		16
# define LENIA_MU		0.15f
# define LENIA_SIGMA	0.015f
# define LENIA_DT		0.1f
# define LENIA_BETA		{0.5f, 1.0f, 0.25f}

typedef struct	s_kcell {
	int		dx;
	int		dy;
	float	w;
}	t_kcell;

typedef struct s_lenia {
	size_t	w;
	size_t	h;
	size_t	ksize;
	float	*cells;
	float	*next;
	float	*pad;
	float	*acc;
	t_kcell	*kernel;
}	t_lenia;


/* Address of the pointer to the program's single Lenia world. */
t_lenia	**lenia_self(void);

/* Allocates the w x h Lenia world (all cells 0) and its kernel. */
t_error	lenia_init(size_t w, size_t h);

/* Builds the ring kernel of the given radius into lenia; weights sum to 1. */
t_error	kernel_init(t_lenia *lenia, int radius);

/* Clears the world and fills a centred size x size square with noise. */
void	lenia_randomize(int size, int density);

/* Advances the world by one step (growth over the ring kernel). */
void	lenia_step(void);

#endif