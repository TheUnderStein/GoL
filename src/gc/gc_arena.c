/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_arena.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 00:58:37 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include "error.h"

static t_arena	*gc_self(void)
{
	static t_arena	storage = (t_arena){
		.head = NULL,
		.new_capacity = 4096
	};
	return (&storage);
}

static void	*node_alloc(void)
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

static t_error	gc_register(t_ArenaNode *node)
{
	t_arena *arena;

	arena = gc_self();
	node->prev = arena->head;
	arena->head = node;
	arena->new_capacity *= 2;
	return (no_error);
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

t_error	gc_cleanup(void)
{
	t_ArenaNode	*arena;
	t_ArenaNode	*tmp;

	arena = gc_self()->head;
	while (arena)
	{
		tmp = arena->prev;
		free(arena->block);
		free(arena);
		arena = tmp;
	}
	gc_self()->head = NULL;
	return (no_error);
}
