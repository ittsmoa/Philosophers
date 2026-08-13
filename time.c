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

long	get_time_us(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000000L + time.tv_usec);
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

	start = get_time_us();
	while (!is_stopped(table))
	{
		remaining = duration * 1000L - (get_time_us() - start);
		if (remaining <= 0)
			break ;
		if (remaining > 2000)
			usleep(1000);
		else
			usleep(100);
	}
}
