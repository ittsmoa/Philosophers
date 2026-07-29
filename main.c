/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xmoa <xmoa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 00:00:00 by xmoa              #+#    #+#             */
/*   Updated: 2026/07/30 00:00:00 by xmoa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_table	table;

	if (parse_arguments(&table, argc, argv) != 0)
	{
		write(2, "Error: invalid arguments\n", 25);
		return (1);
	}
	if (init_table(&table) != 0)
	{
		write(2, "Error: initialization failed\n", 29);
		return (1);
	}
	if (run_simulation(&table) != 0)
	{
		destroy_table(&table);
		return (1);
	}
	destroy_table(&table);
	return (0);
}
