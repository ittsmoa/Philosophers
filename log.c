/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xmoa <xmoa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/07/30 00:00:00 by xmoa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(t_philo *philo, char *message)
{
	t_table	*table;
	int		can_print;
	long	timestamp;

	table = philo->table;
	pthread_mutex_lock(&table->print_lock);
	pthread_mutex_lock(&table->state_lock);
	can_print = !table->stopped;
	timestamp = get_time_ms() - table->start_time;
	pthread_mutex_unlock(&table->state_lock);
	if (can_print)
		printf("%ld %d %s\n", timestamp, philo->id, message);
	pthread_mutex_unlock(&table->print_lock);
}

void	print_death(t_table *table, int id, long timestamp)
{
	pthread_mutex_lock(&table->print_lock);
	printf("%ld %d died\n", timestamp, id);
	pthread_mutex_unlock(&table->print_lock);
}
