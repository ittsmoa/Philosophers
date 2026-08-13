/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moatieh <moatieh@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 18:24:02 by moatieh           #+#    #+#             */
/*   Updated: 2026/08/12 21:39:24 by moatieh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	join_threads(t_table *table, int count)
{
	int	index;

	index = 0;
	while (index < count)
	{
		pthread_join(table->philos[index].thread, NULL);
		index++;
	}
}

static int	abort_threads(t_table *table, int created)
{
	pthread_mutex_lock(&table->state_lock);
	table->stopped = 1;
	table->started = 1;
	pthread_mutex_unlock(&table->state_lock);
	join_threads(table, created);
	write(2, "Error: thread creation failed\n", 30);
	return (1);
}

static void	wait_until_ready(t_table *table)
{
	int	ready;

	ready = 0;
	while (!ready)
	{
		pthread_mutex_lock(&table->state_lock);
		ready = (table->ready_count == table->count);
		pthread_mutex_unlock(&table->state_lock);
		if (!ready)
			usleep(100);
	}
}

static void	begin_simulation(t_table *table)
{
	int	index;

	pthread_mutex_lock(&table->state_lock);
	table->start_time = get_time_us();
	index = 0;
	while (index < table->count)
	{
		table->philos[index].last_meal = table->start_time;
		index++;
	}
	table->started = 1;
	pthread_mutex_unlock(&table->state_lock);
}

int	run_simulation(t_table *table)
{
	int	index;

	index = 0;

	    
	while (index < table->count)
	{
		if (pthread_create(&table->philos[index].thread, NULL,
				philosopher_routine, &table->philos[index]) != 0)
			return (abort_threads(table, index));
		index++;
	}
	wait_until_ready(table);
	begin_simulation(table);
	monitor_simulation(table);
	join_threads(table, table->count);
	return (0);
}
