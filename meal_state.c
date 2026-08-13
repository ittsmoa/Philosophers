/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal_state.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moatieh <moatieh@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 18:23:23 by moatieh           #+#    #+#             */
/*   Updated: 2026/08/12 18:24:21 by moatieh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	finish_meal(t_philo *philo)
{
	t_table	*table;
	int		running;

	table = philo->table;
	pthread_mutex_lock(&table->state_lock);
	if (!table->stopped && table->required_meals > 0)
	{
		philo->meals++;
		if (philo->meals == table->required_meals)
			table->completed_count++;
		if (table->completed_count == table->count)
			table->stopped = 1;
	}
	running = !table->stopped;
	pthread_mutex_unlock(&table->state_lock);
	return (running);
}

void	thinking_pause(t_philo *philo)
{
	long	delay;

	if (philo->table->count % 2 == 0)
		return ;
	delay = philo->table->time_to_eat * 2
		- philo->table->time_to_sleep;
	if (delay > 0)
		precise_sleep(philo->table, delay / 2);
}
