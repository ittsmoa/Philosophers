/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moatieh <moatieh@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/08/13 18:23:01 by moatieh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	lock_fork(t_philo *philo, pthread_mutex_t *fork)
{
	pthread_mutex_lock(fork);
	if (is_stopped(philo->table))
	{
		pthread_mutex_unlock(fork);
		return (0);
	}
	print_status(philo, "has taken a fork");
	return (1);
}

static int	take_single_fork(t_philo *philo)
{
	if (!lock_fork(philo, philo->left_fork))
		return (0);
	while (!is_stopped(philo->table))
		usleep(100);
	pthread_mutex_unlock(philo->left_fork);
	return (0);
}

int	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->table->count == 1)
		return (take_single_fork(philo));
	first = philo->left_fork;
	second = philo->right_fork;
	if (philo->id % 2 == 0)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	if (!lock_fork(philo, first))
		return (0);
	if (!lock_fork(philo, second))
	{
		pthread_mutex_unlock(first);
		return (0);
	}
	return (1);
}

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

int	begin_meal(t_philo *philo)
{
	t_table	*table;

	table = philo->table;
	pthread_mutex_lock(&table->state_lock);
	if (table->stopped)
	{
		pthread_mutex_unlock(&table->state_lock);
		return (0);
	}
	philo->last_meal = get_time_us();
	pthread_mutex_unlock(&table->state_lock);
	print_status(philo, "is eating");
	return (1);
}
