#ifndef ARENA_H
# define ARENA_H

# define ARENA_ALIGN		16
# define ARENA_BLOCK_SIZE	65536

# include <stddef.h>

typedef enum e_arena {
	ARENA_PERM,
	ARENA_TEMP,
	ARENA_CLIPBOARD,
	ARENA_WORLD,
	ARENA_KERNEL,
	ARENA_COUNT
}	t_arena;

/* State of ARENA_TEMP saved by arena_mark, restored by arena_release. */
typedef struct s_arena_mark {
	void	*small;
	void	*big;
	size_t	used;
}	t_arena_mark;

/* Rolls ARENA_TEMP back to its current state when the enclosing block exits. */
# define ARENA_SCOPE \
	t_arena_mark arena_scope_mark_ \
	__attribute__((cleanup(arena_release))) = arena_mark()

/* Returns size bytes of zeroed, 16-byte aligned memory from arena id. */
void			*arena_alloc(t_arena id, size_t size);

/* Frees every allocation made with arena_alloc in arena id. */
void			arena_clear(t_arena id);

/* Frees every allocation made with arena_alloc, in every arena. */
void			arena_cleanup(void);

/* Saves the current state of ARENA_TEMP. */
t_arena_mark	arena_mark(void);

/* Frees everything allocated in ARENA_TEMP since mark was taken. */
void			arena_release(t_arena_mark *mark);

#endif
