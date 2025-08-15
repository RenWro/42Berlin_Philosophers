/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 06:36:54 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:41 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/philosophers.h"

/*
 * Allocates memory for thread IDs, forks, and philosopher structures.
 * Returns 0 on success, or calls error() if allocation fails.
 */
int	alloc(t_data *table)
{
	table->tid = malloc(sizeof(pthread_t) * table->philo_num);
	if (!table->tid)
		return (error(ALLOC_ERR_1, table));
	table->forks = malloc(sizeof(pthread_mutex_t) * table->philo_num);
	if (!table->forks)
		return (error(ALLOC_ERR_2, table));
	table->philos = malloc(sizeof(t_philo) * table->philo_num);
	if (!table->philos)
		return (error(ALLOC_ERR_3, table));
	return (0);
}

/*
 * Initializes all fork mutexes and assigns left/right fork pointers
 * to each philosopher according to the circular table setup.
 */
int	init_forks(t_data *table)
{
	int	index;

	index = -1;
	while (++index < table->philo_num)
		pthread_mutex_init(&table->forks[index], NULL);
	index = 0;
	table->philos[0].l_fork = &table->forks[0];
	table->philos[0].r_fork = &table->forks[table->philo_num - 1];
	index = 1;
	while (index < table->philo_num)
	{
		table->philos[index].l_fork = &table->forks[index];
		table->philos[index].r_fork = &table->forks[index - 1];
		index++;
	}
	return (0);
}

/*
 * Initializes philosopher fields with default values and links them
 * to the shared data structure. Also initializes each philosopher's lock.
 */
void	init_philos(t_data *table)
{
	int	index;

	index = 0;
	while (index < table->philo_num)
	{
		table->philos[index].data = table;
		table->philos[index].id = index + 1;
		table->philos[index].time_to_die = table->death_time;
		table->philos[index].eat_cont = 0;
		table->philos[index].eating = 0;
		table->philos[index].status = 0;
		pthread_mutex_init(&table->philos[index].lock, NULL);
		index++;
	}
}

/*
 * Parses and validates input arguments. Sets simulation parameters,
 * initializes global synchronization primitives, and resets counters.
 */
int	init_data(t_data *table, char **argv, int argc)
{
	table->philo_num = (int)convert_string_to_long(argv[1]);
	table->death_time = (uint64_t)convert_string_to_long(argv[2]);
	table->eat_time = (uint64_t)convert_string_to_long(argv[3]);
	table->sleep_time = (uint64_t)convert_string_to_long(argv[4]);
	if (argc == 6)
		table->meals_nb = (int)convert_string_to_long(argv[5]);
	else
		table->meals_nb = -1;
	if (table->philo_num <= 0 || table->philo_num > 200 || table->death_time < 0
		|| table->eat_time < 0 || table->sleep_time < 0)
		return (error(ERR_IN_2, NULL));
	table->dead = 0;
	table->finished = 0;
	pthread_mutex_init(&table->write, NULL);
	pthread_mutex_init(&table->lock, NULL);
	return (0);
}

/*
 * High-level initialization routine that runs all setup steps in order:
 * - Parse and validate arguments
 * - Allocate resources
 * - Initialize forks
 * - Initialize philosophers
 */
int	init(t_data *table, char **argv, int argc)
{
	if (init_data(table, argv, argc))
		return (1);
	if (alloc(table))
		return (1);
	if (init_forks(table))
		return (1);
	init_philos(table);
	return (0);
}
