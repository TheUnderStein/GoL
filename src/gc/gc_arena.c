/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_arena.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/03 19:51:16 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include "error.h"

static t_ArenaNode	**gc_head(void)
{
	static t_ArenaNode	*storage = NULL;

	return (&storage);
}

static t_ArenaNode *node_alloc(size_t capacity)
{
	t_ArenaNode		*node;

	// node = mmap(NULL, sizeof(t_ArenaNode), PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	node = malloc(sizeof(t_ArenaNode));
	if (!node)
		return (NULL);
	// node->block = mmap(NULL, capacity * sizeof(*node->block), PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	node->block = malloc(capacity * sizeof(*node->block));
	if (!node->block)
 		// return (munmap(node, sizeof(t_ArenaNode)), NULL);
 		return (free(node), NULL);
	node->prev = *gc_head();
	node->used = 0;
	node->capacity = capacity;
	memset(node->block, 0, capacity);
	*gc_head() = node;
	return (node);
}

t_error	gc_cleanup(void)
{
	t_ArenaNode	*head;
	t_ArenaNode	*tmp;

	head = *gc_head();
	while (head)
	{
		tmp = head->prev;
		// FOR unmap
		// munmap(head->block, head->capacity * sizeof(*head->block));
		// munmap(head, sizeof(t_ArenaNode));
		free(head->block);
		free(head);
		head = tmp;
	}
	*gc_head() = NULL;
	return (no_error);
}

void	*gc_alloc(size_t size)
{
	t_ArenaNode	*node;

	size = (size + GC_ALIGN - 1) & ~(size_t)(GC_ALIGN - 1);
	node = *gc_head();

	while (node && node->capacity - node->used < size)
		node = node->prev;
	if (!node)
	{
		if (size > GC_BLOCK_SIZE)
			node = node_alloc(size);
		else
			node = node_alloc(GC_BLOCK_SIZE);
		if (!node)
			return (NULL);
	}
	node->used += size;
	return (&node->block[node->used - size]);
}


