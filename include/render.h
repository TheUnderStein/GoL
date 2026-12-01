/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:08:26 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 18:08:27 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "error.h"

# define CLEAR_HOME		"\033[2J\033[H"
# define COLOR_ALIVE	"\033[34m"
# define COLOR_DEAD		"\033[37m"
# define COLOR_RESET	"\033[0m"
# define COLOR_LEN		5
# define CELL_CHAR		"██"
# define CELL_LEN		6
# define CELL_COLS		2

t_error	render(void);

#endif
