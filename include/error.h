/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:17:50 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 17:41:41 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_H
# define ERROR_H

typedef enum e_error
{
	no_error		= 0,
	alloc_error		= -1,
	self_error		= -2,
	not_found_error = -3,
	init_error		= -4,
	argument_error	= -5,
	render_error	= -6,
	file_error		= -7,
}	t_error;

#endif