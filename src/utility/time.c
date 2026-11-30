/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 15:49:30 by adeville          #+#    #+#             */
/*   Updated: 2026/10/22 16:19:04 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utility.h"

/* static start time shared by every time function */
static t_time	*time_self(void)
{
	static t_time	start;

	return (&start);
}

/* call once in main, inside the start gate, before broadcasting the go */
void	time_start(void)
{
	gettimeofday(time_self(), NULL);
}

/* time elapsed since time_start() */
t_time	get_time(void)
{
	t_time	now;
	t_time	*start;

	gettimeofday(&now, NULL);
	start = time_self();
	now.tv_sec -= start->tv_sec;
	now.tv_usec -= start->tv_usec;
	if (now.tv_usec < 0)
	{
		now.tv_sec--;
		now.tv_usec += 1000000;
	}
	return (now);
}

/* seconds to ms plus whole ms of microseconds, the rest truncated */
long	time_to_ms(t_time time)
{
	return (time.tv_sec * 1000 + time.tv_usec / 1000);
}

/*
** sleeps ms milliseconds; if stop is given, gives up as soon as *stop is set.
** returns 1 if the full time elapsed, 0 if interrupted.
*/
int	ms_timer(long ms, int *stop, pthread_mutex_t *stop_lock)
{
	long	end;
	int		stopped;

	end = time_to_ms(get_time()) + ms;
	stopped = 0;
	while (!stopped && time_to_ms(get_time()) < end)
	{
		usleep(500);
		if (stop)
		{
			pthread_mutex_lock(stop_lock);
			stopped = *stop;
			pthread_mutex_unlock(stop_lock);
		}
	}
	return (!stopped);
}
