/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xmoa <xmoa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/07/30 00:00:00 by xmoa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	wait_for_start(t_philo *philo)
{
	t_table	*table;
	int		started;
	int		stopped;

	table = philo->table;
	pthread_mutex_lock(&table->state_lock);
	table->ready_count++;
	pthread_mutex_unlock(&table->state_lock);
	started = 0;
	while (!started)
	{
		pthread_mutex_lock(&table->state_lock);
		started = table->started;
		stopped = table->stopped;
		pthread_mutex_unlock(&table->state_lock);
		if (!started)
			usleep(100);
	}
	return (!stopped);
}

static int	eat_once(t_philo *philo)
{
	int	running;

	if (!take_forks(philo))
		return (0);
	if (!begin_meal(philo))
	{
		release_forks(philo);
		return (0);
	}
	precise_sleep(philo->table, philo->table->time_to_eat);
	running = finish_meal(philo);
	release_forks(philo);
	return (running);
}

void	*philosopher_routine(void *argument)
{
	t_philo	*philo;

	philo = (t_philo *)argument;
	if (!wait_for_start(philo))
		return (NULL);
	if (philo->id % 2 == 0)
		precise_sleep(philo->table, philo->table->time_to_eat / 2);
	while (!is_stopped(philo->table))
	{
		if (!eat_once(philo))
			break ;
		print_status(philo, "is sleeping");
		precise_sleep(philo->table, philo->table->time_to_sleep);
		if (is_stopped(philo->table))
			break ;
		print_status(philo, "is thinking");
		thinking_pause(philo);
	}
	return (NULL);
}
