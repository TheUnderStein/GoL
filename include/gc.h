/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:50:15 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 10:53:59 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GC_H
# define GC_H

# include "dependencies.h"
# include "error.h"

# define GC_ALIGN 16 
# define GC_BLOCK_SIZE 4096

typedef struct s_ArenaNode {
	struct s_ArenaNode	*prev;
	size_t				used;
	size_t				capacity;
	unsigned char		*block;
}	t_ArenaNode;


/* Frees every allocation made with gc_alloc at once. */
t_error	gc_cleanup(void);

/* Returns size bytes of zeroed, 16-byte aligned arena memory. */
void	*gc_alloc(size_t size);

#endif