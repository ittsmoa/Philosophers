/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moatieh <moatieh@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/08/13 19:13:20 by moatieh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	find_dead_philosopher(t_table *table, long now)
{
	int	index;

	index = 0;
	while (index < table->count)
	{
		if (now - table->philos[index].last_meal
			>= table->time_to_die * 1000L)
			return (index);
		index++;
	}
	return (-1);
}

void	monitor_simulation(t_table *table)
{
	int		dead;
	long	now;
	long	timestamp;

	while (1)
	{
		pthread_mutex_lock(&table->state_lock);
		if (table->stopped)
		{
			(void)pthread_mutex_unlock(&table->state_lock);
			return ;
		}
		now = get_time_us();
		dead = find_dead_philosopher(table, now);
		if (dead >= 0)
			table->stopped = 1;
		timestamp = (now - table->start_time) / 1000L;
		pthread_mutex_unlock(&table->state_lock);
		if (dead >= 0)
			return (print_death(table, dead + 1, timestamp));
		usleep(500);
	}
}
