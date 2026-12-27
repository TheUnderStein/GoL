#include "arena_internal.h"

/*
** Frees every block and its node in one list of arena id, then empties it.
*/
static void	clear_list(t_arena id, t_arena_list list)
{
	t_arena_node	*head;
	t_arena_node	*tmp;

	head = *arena_head(id, list);
	while (head)
	{
		tmp = head->prev;
		free(head->block);
		free(head);
		head = tmp;
	}
	*arena_head(id, list) = NULL;
}

/*
** Frees both lists of arena id. Every pointer arena_alloc returned for that
** arena becomes invalid.
*/
void	arena_clear(t_arena id)
{
	if (id < 0 || id >= ARENA_COUNT)
		return ;
	clear_list(id, ARENA_SMALL);
	clear_list(id, ARENA_BIG);
}

/*
** Frees every arena. Every pointer arena_alloc returned becomes invalid.
*/
void	arena_cleanup(void)
{
	for (int i = 0; i < ARENA_COUNT; i++)
		arena_clear(i);
}
