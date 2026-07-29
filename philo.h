/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xmoa <xmoa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/07/30 00:00:00 by xmoa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_table	t_table;

typedef struct s_philo
{
	int				id;
	int				meals;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_table			*table;
}	t_philo;

struct s_table
{
	int				count;
	int				required_meals;
	int				ready_count;
	int				completed_count;
	int				started;
	int				stopped;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			start_time;
	pthread_mutex_t	state_lock;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	*forks;
	t_philo			*philos;
};

int		parse_arguments(t_table *table, int argc, char **argv);
int		init_table(t_table *table);
void	destroy_table(t_table *table);
int		run_simulation(t_table *table);
void	*philosopher_routine(void *argument);
void	monitor_simulation(t_table *table);

long	get_time_ms(void);
int		is_stopped(t_table *table);
void	precise_sleep(t_table *table, long duration);
void	print_status(t_philo *philo, char *message);
void	print_death(t_table *table, int id, long timestamp);

int		take_forks(t_philo *philo);
void	release_forks(t_philo *philo);
int		begin_meal(t_philo *philo);
int		finish_meal(t_philo *philo);
void	thinking_pause(t_philo *philo);

#endif
