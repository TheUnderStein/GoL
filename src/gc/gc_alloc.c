/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_alloc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/11/30 20:47:20 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

void	*node_alloc(void)
{
	unsigned char	*arena;
	t_ArenaNode		*node;
	t_arena			*self;

	self = gc_self();
	node = malloc(sizeof(t_ArenaNode));
	arena = malloc(self->new_capacity * sizeof(*arena));
	if (!node || !arena)
		return (NULL);
	*node = (t_ArenaNode){
		.prev = NULL,
		.used = 0,
		.capacity = self->new_capacity,
		.block = (unsigned char *)arena
	};
	return (node);
}

void	*gc_alloc(size_t size)
{
	t_ArenaNode	*node;
	t_arena	*arena;
	
	arena = gc_self();
	if (!arena->head || size > (arena->head->capacity - arena->head->used))
	{
		node = node_alloc();
		if (!node)
			return (NULL);
		memset((void *)node->block, 0, arena->new_capacity);
		gc_register(node);
		node->used += size;
		return ((void *)&node->block[node->used - size]);
	}
	arena->head->used += size;
	return ((void *)&arena->head->block[arena->head->used - size]);
}