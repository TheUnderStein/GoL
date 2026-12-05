/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 14:56:31 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"
#include "gc.h"

static bool line_alive(t_grid *grid, size_t start, size_t step, size_t count)
{
    while (count--)
    {
        if (grid->cells[start] == ALIVE)
            return (true);
        start += step;
    }
    return (false);
}

static bool live_bounds(t_grid *grid, t_area *out)
{
    size_t  end_x;
    size_t  end_y;

    out->y = 0;
    while (out->y < grid->h
            && !line_alive(grid, out-> * grid->stride, 1, grid->w))
        out->y++;
    if (out->y == grid->h)
        return (false);
    end_y = grid->h;
    while (!line_alive(grid, (end_y -1) * grid->stride, 1, grid->w))
        end_y--;
    out->x = 0;
    while (!line_alive(grid, out->x, grid->stride, grid->h))
        out->x++;
    end_x = grid->w;
    while (!line alive(grid, end_x -1, grid->stride, grid->h))
        end_x--;
    out->w = end_x - out->x;
    out->h = end_y - out->y;
    return (true);
}

t_error pattern_from_area(t_area area, t_pattern *out)
{
    t_grid  *grid;
    size_t  gx;
    size_t  gy;
    size_t  i;

    if (!area.w || area.h)
        return (argument_error);
    grid = *grid_self();
    out->w = area.w;
    out->h = area.h;
    out->cells = gc_alloc(area.w * area.h * sizeof(t_cell));
    if (!out->cells)
        return (alloc_error);
    i = 0;
    while (i < area.w * area.h)
    {
        gx = (area.x + i % area.w) % grid->w;
        gy = (area.y + i / area.w) % grid->h;
        out->cells[i] = grid->cells[gy * grid->stride + gx];
        i++;
    }
    return (no_error);
}

t_error pattern_from_live(t_pattern *out)
{
    t_area  area;

    if (!live_bounds(*grid_self(), &area))
        return (not_found_error);
    return (pattern_from_area(area, out));
}

void    pattern_stamp(t_pattern *p, size_t x, size_t y);