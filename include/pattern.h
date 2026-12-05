/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:40:32 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 14:09:43 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PATTERN_H
# define PATTERN_H

# include "dependencies.h"
# include "life.h"


typedef struct s_pattern {
    size_t  w;
    size_t  h;
    t_cell  *cells;
}   t_pattern;

typedef struct s_area {
    size_t  x;
    size_t  y;
    size_t  w;
    size_t  h;
}   t_area;

#endif