/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xmoa <xmoa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/07/30 00:00:00 by xmoa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	parse_positive(char *text, long *value)
{
	long	number;
	int		index;

	if (text == NULL || text[0] == '\0')
		return (1);
	number = 0;
	index = 0;
	while (text[index] != '\0')
	{
		if (text[index] < '0' || text[index] > '9')
			return (1);
		number = number * 10 + (text[index] - '0');
		if (number > INT_MAX)
			return (1);
		index++;
	}
	if (number == 0)
		return (1);
	*value = number;
	return (0);
}

int	parse_arguments(t_table *table, int argc, char **argv)
{
	long	value;

	if (argc != 5 && argc != 6)
		return (1);
	if (parse_positive(argv[1], &value) != 0)
		return (1);
	table->count = (int)value;
	if (parse_positive(argv[2], &table->time_to_die) != 0
		|| parse_positive(argv[3], &table->time_to_eat) != 0
		|| parse_positive(argv[4], &table->time_to_sleep) != 0)
		return (1);
	table->required_meals = -1;
	if (argc == 6)
	{
		if (parse_positive(argv[5], &value) != 0)
			return (1);
		table->required_meals = (int)value;
	}
	return (0);
}
