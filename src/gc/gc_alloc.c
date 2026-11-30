/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_alloc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 00:05:36 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

void	*node_alloc(void)
{
	unsigned char	*block;
	t_ArenaNode		*node;
	t_arena			*self;

	self = gc_self();
	node = malloc(sizeof(t_ArenaNode));
	block = malloc(self->new_capacity * sizeof(*block));
	if (!node || !block)
 		return (free(node), free(block), NULL);
	*node = (t_ArenaNode){
		.prev = NULL,
		.used = 0,
		.capacity = self->new_capacity,
		.block = (unsigned char *)block
	};
	return (node);
}

void	*gc_alloc(size_t size)
{
	t_ArenaNode	*node;
	t_arena	*arena;
	
	size = (size + GC_ALIGN - 1) & ~(size_t)(GC_ALIGN - 1);
	arena = gc_self();
	if (!arena->head || size > (arena->head->capacity - arena->head->used))
	{
		while (arena->new_capacity < size)
			arena->new_capacity *= 2;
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