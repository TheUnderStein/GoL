/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utility.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 15:41:55 by adeville          #+#    #+#             */
/*   Updated: 2026/11/30 18:24:23 by adeville         ###   ########.fr       */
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

/* sets the simulation's time origin; call once, before any get_time */
void			time_start(void);

/* time elapsed since time_start, never negative once started */
t_time			get_time(void);

/* time converted to milliseconds, sub-ms part truncated */
long			time_to_ms(t_time time);

/*
** sleeps ms milliseconds, giving up early once *stop is set.
** stop may be NULL to always sleep the full time; otherwise stop_lock
** must be the mutex protecting *stop.
** returns 1 if the full time elapsed, 0 if interrupted.
*/
int				ms_timer(long ms, int *stop, pthread_mutex_t *stop_lock);

#endif
