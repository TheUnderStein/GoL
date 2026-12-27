#include "arena_internal.h"

/*
** Holds every arena's lists of blocks. Returns the address of the pointer to
** the newest block of one list, so it can be read and replaced.
*/
t_arena_node	**arena_head(t_arena id, t_arena_list list)
{
	static t_arena_node	*storage[ARENA_COUNT][ARENA_LIST_COUNT];

	return (&storage[id][list]);
}

/*
** Creates a block of cap bytes, zeroed, and puts it at the head of the given
** list. Returns it, or NULL if an allocation fails.
*/
static t_arena_node	*node_alloc(t_arena id, t_arena_list list, size_t cap)
{
	t_arena_node	*node;

	if (id < 0 || id >= ARENA_COUNT)
		return (NULL);
	node = malloc(sizeof(t_arena_node));
	if (!node)
		return (NULL);
	node->block = calloc(cap, sizeof(*node->block));
	if (!node->block)
		return (free(node), NULL);
	node->prev = *arena_head(id, list);
	node->used = 0;
	node->capacity = cap;
	*arena_head(id, list) = node;
	return (node);
}

/*
** Returns size bytes of zeroed memory, size being rounded up to a multiple of
** ARENA_ALIGN. Allocations over ARENA_BLOCK_SIZE / 4 get their own block in
** the big list; the others go in the newest small block, or a new
** ARENA_BLOCK_SIZE block when it has no room left. Memory is freed by
** arena_clear, arena_cleanup or arena_release, never one allocation at a
** time. Returns NULL on failure.
*/
void	*arena_alloc(t_arena id, size_t size)
{
	t_arena_node	*node;

	if (size > SIZE_MAX - ARENA_ALIGN)
		return (NULL);
	if (id < 0 || id >= ARENA_COUNT)
		return (NULL);
	if (size == 0)
		size = ARENA_ALIGN;
	size = (size + ARENA_ALIGN - 1) & ~(size_t)(ARENA_ALIGN - 1);
	if (size > ARENA_BLOCK_SIZE / 4)
	{
		node = node_alloc(id, ARENA_BIG, size);
		if (!node)
			return (NULL);
		node->used = size;
		return (node->block);
	}
	node = *arena_head(id, ARENA_SMALL);
	if (!node || node->capacity - node->used < size)
	{
		node = node_alloc(id, ARENA_SMALL, ARENA_BLOCK_SIZE);
		if (!node)
			return (NULL);
	}
	node->used += size;
	return (&node->block[node->used - size]);
}

/*
** Saves the head of both ARENA_TEMP lists and how full the newest small block
** is.
*/
t_arena_mark	arena_mark(void)
{
	t_arena_node	*small;
	t_arena_node	*big;

	small = *arena_head(ARENA_TEMP, ARENA_SMALL);
	big = *arena_head(ARENA_TEMP, ARENA_BIG);
	return ((t_arena_mark){small, big, small ? small->used : 0});
}

/*
** Frees the blocks of one ARENA_TEMP list from its head down to stop,
** excluded. Returns the new head.
*/
static t_arena_node	*pop_until(t_arena_list list, void *stop)
{
	t_arena_node	*head;
	t_arena_node	*tmp;

	head = *arena_head(ARENA_TEMP, list);
	while (head && head != stop)
	{
		tmp = head->prev;
		free(head->block);
		free(head);
		head = tmp;
	}
	*arena_head(ARENA_TEMP, list) = head;
	return (head);
}

/*
** Frees every ARENA_TEMP block created since mark, then zeroes the part of the
** marked small block used since then and restores its fill level.
*/
void	arena_release(t_arena_mark *mark)
{
	t_arena_node	*small;

	pop_until(ARENA_BIG, mark->big);
	small = pop_until(ARENA_SMALL, mark->small);
	if (!small)
		return ;
	memset(&small->block[mark->used], 0, small->used - mark->used);
	small->used = mark->used;
}
