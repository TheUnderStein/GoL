/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:50:15 by adeville          #+#    #+#             */
/*   Updated: 2026/11/30 17:04:25 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GC_H
# define GC_H

# include "dependencies.h"

typedef struct s_arena {
	struct s_arena	*prev;
	size_t			used;
	size_t			capacity;
	unsigned char	*arena;
}	t_arena;


#endif