/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:50:15 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 00:06:19 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GC_H
# define GC_H

# include "dependencies.h"
# include "error.h"

# define GC_ALIGN 16 

typedef struct s_ArenaNode {
	struct s_ArenaNode	*prev;
	size_t				used;
	size_t				capacity;
	unsigned char		*block;
}	t_ArenaNode;

typedef struct s_arena{
	t_ArenaNode	*head;
	size_t		new_capacity;
}	t_arena;

t_arena	*gc_self(void);
t_error	gc_cleanup(void);
void	*node_alloc(void);
void	*gc_alloc(size_t size);
t_error	gc_register(t_ArenaNode *node);

#endif