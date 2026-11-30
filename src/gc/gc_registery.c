/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_registery.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:11:57 by adeville          #+#    #+#             */
/*   Updated: 2026/11/30 20:29:53 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"
#include "error.h"

t_arena	*gc_self(void)
{
	static t_arena	storage = (t_arena){
		.head = NULL,
		.new_capacity = 4096
	};

	return (&storage);
}

t_error	gc_register(t_ArenaNode *node)
{
	t_arena *arena;  
	
	arena = gc_self();
	node->prev = arena->head;
	arena->head = node;
	arena->new_capacity *= 2;
	return (no_error);
}