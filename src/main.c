/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 20:46:38 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:43 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/philosophers.h"

/*
 * Handles the special case of a single philosopher.
 * A single philosopher cannot eat because there is only one fork.
 * The philosopher will take the fork, wait for the time_to_die,
 * and then die. This function simulates this without creating complex threads.
 */
int	handle_single_philosopher(t_data *data)
{
	data->start_time = get_current_time_ms();
	print_status_message(TAKE_FORKS, &data->philos[0]);
	ft_usleep(data->death_time);
	print_status_message(DIED, &data->philos[0]);
	ft_exit(data);
	return (0);
}

/*
 * Frees dynamically allocated memory in the data struct.
 */
void	clear_data(t_data *data)
{
	if (data->tid)
		free(data->tid);
	if (data->forks)
		free(data->forks);
	if (data->philos)
		free(data->philos);
}

/*
 * Destroys all mutexes and frees allocated memory.
 */
void	ft_exit(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->philo_num)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philos[i].lock);
	}
	pthread_mutex_destroy(&data->write);
	pthread_mutex_destroy(&data->lock);
	clear_data(data);
}

/*
 * Prints an error message and performs cleanup, if necessary.
 */
int	error(char *str, t_data *data)
{
	printf("%s\n", str);
	if (data)
		ft_exit(data);
	return (1);
}

/*
 * Main function: validates input, initializes data, starts threads,
 * and handles final cleanup.
 */
int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 5 || argc > 6)
	{
		printf("Usage: ./philo <num_philos> <time_to_die> <time_to_eat> "
			"<time_to_sleep> [meals_per_philo]\n");
		return (1);
	}
	if (validate_input(argv))
		return (1);
	if (init(&data, argv, argc))
		return (1);
	if (data.philo_num == 1)
		return (handle_single_philosopher(&data));
	if (initialize_philosopher_threads(&data))
		return (1);
	ft_exit(&data);
	return (0);
}
