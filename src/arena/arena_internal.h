#ifndef ARENA_INTERNAL_H
# define ARENA_INTERNAL_H

# include "arena.h"
# include <stdint.h>
# include <stdlib.h>
# include <string.h>
/* Private to the allocator: include only from arena_*.c files. */

/* One block of memory, linked to the previous (older) block of its list. */
typedef struct s_arena_node {
	struct s_arena_node	*prev;
	size_t				used;
	size_t				capacity;
	unsigned char		*block;
}	t_arena_node;

/* Each arena has two lists: shared blocks, and one block per big allocation. */
typedef enum e_arena_list {
	ARENA_SMALL,
	ARENA_BIG,
	ARENA_LIST_COUNT
}	t_arena_list;

/* Address of the newest block's pointer for list `list` of arena id. */
t_arena_node	**arena_head(t_arena id, t_arena_list list);

#endif
