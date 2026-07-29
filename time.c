/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xmoa <xmoa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/07/30 00:00:00 by xmoa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000L + time.tv_usec / 1000L);
}

int	is_stopped(t_table *table)
{
	int	stopped;

	pthread_mutex_lock(&table->state_lock);
	stopped = table->stopped;
	pthread_mutex_unlock(&table->state_lock);
	return (stopped);
}

void	precise_sleep(t_table *table, long duration)
{
	long	start;
	long	remaining;

	start = get_time_ms();
	while (!is_stopped(table))
	{
		remaining = duration - (get_time_ms() - start);
		if (remaining <= 0)
			break ;
		if (remaining > 2)
			usleep(500);
		else
			usleep(100);
	}
}
