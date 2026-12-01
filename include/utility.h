/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utility.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 15:41:55 by adeville          #+#    #+#             */
/*   Updated: 2026/12/01 01:07:48 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILITY_H
# define UTILITY_H
# include "dependencies.h"

typedef struct timeval	t_time;

/* length of the non-NULL string str */
int				ft_strlen(char *str);

/*
** compares at most n chars of the non-NULL strings s1 and s2, as strncmp:
** < 0, 0 or > 0 when s1 sorts before, equal to or after s2.
*/
int				ft_strncmp(const char *s1, const char *s2, size_t n);

#endif
