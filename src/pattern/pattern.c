/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 14:34:17 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"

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

static bool live_bounds(t_grid *grid, t_area *out);

t_error pattern_from_area(t_area area, t_pattern *out);

t_error pattern_from_live(t_pattern *out);

void    pattern_stamp(t_pattern *p, size_t x, size_t y);