/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moatieh <moatieh@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/08/13 19:30:55 by moatieh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	allocate_arrays(t_table *table)
{
	table->forks = malloc(sizeof(pthread_mutex_t) * table->count);
	table->philos = malloc(sizeof(t_philo) * table->count);
	if (table->forks == NULL || table->philos == NULL)
	{
		free(table->forks);
		free(table->philos);
		return (1);
	}
	return (0);
}

static int	init_shared_mutexes(t_table *table)
{
	if (pthread_mutex_init(&table->state_lock, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&table->print_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&table->state_lock);
		return (1);
	}
	return (0);
}

static int	init_forks(t_table *table)
{
	int	index;

	index = 0;
	while (index < table->count)
	{
		if (pthread_mutex_init(&table->forks[index], NULL) != 0)
		{
			while (index > 0)
				pthread_mutex_destroy(&table->forks[--index]);
			return (1);
		}
		index++;
	}
	return (0);
}

static void	init_philosophers(t_table *table)
{
	int	index;

	index = 0;
	while (index < table->count)
	{
		table->philos[index].id = index + 1;
		table->philos[index].meals = 0;
		table->philos[index].last_meal = 0;
		table->philos[index].left_fork = &table->forks[index];
		table->philos[index].right_fork
			= &table->forks[(index + 1) % table->count];
		table->philos[index].table = table;
		index++;
	}
}

int	init_table(t_table *table)
{
	table->ready_count = 0;
	table->completed_count = 0;
	table->started = 0;
	table->stopped = 0;
	table->start_time = 0;
	if (allocate_arrays(table) != 0)
		return (1);
	if (init_shared_mutexes(table) != 0)
	{
		free(table->forks);
		free(table->philos);
		return (1);
	}
	if (init_forks(table) != 0)
	{
		pthread_mutex_destroy(&table->print_lock);
		pthread_mutex_destroy(&table->state_lock);
		free(table->forks);
		free(table->philos);
		return (1);
	}
	init_philosophers(table);
	return (0);
}
