#include "render.h"

/*
** Builds the world from scratch from cfg. Frees the old one first: the Life
** grid and the Lenia world (ARENA_WORLD), and the Lenia kernel and padded
** copy (ARENA_KERNEL). Then creates the Life grid (always, even in Lenia
** mode: the camera reads its size), the Lenia world in Lenia mode, a texture
** of the matching size, and places the first random square. Also sets
** cfg->step_ms for the mode. Nothing may read the world between the clear and
** the end of this function. On error the world is unusable, so the caller
** must stop the program.
*/
t_error	world_rebuild(t_data *cfg)
{
	size_t	w;
	size_t	h;

	arena_clear(ARENA_WORLD);
	arena_clear(ARENA_KERNEL);
	w = cfg->width / CELL_MIN;
	h = cfg->height / CELL_MIN;
	if (grid_init(w, h, cfg->birth, cfg->survive) != no_error)
		return (alloc_error);
	cfg->step_ms = STEP_MS;
	if (cfg->lenia)
	{
		cfg->step_ms = LENIA_MS;
		return (lenia_setup(cfg));
	}
	if (texture_init(w, h) != no_error)
		return (init_error);
	grid_randomize(cfg->size, cfg->density);
	return (no_error);
}
