/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 06:41:04 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:44 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/philosophers.h"

/*
 * Monitor thread that checks if all philosophers have reached the meal target.
 * It uses the global mutex for safe access to shared data.
 */
void	*monitor_finished_meals(void *data_pointer)
{
	t_philo	*philo;

	philo = (t_philo *)data_pointer;
	while (!simulation_finished(philo->data))
	{
		pthread_mutex_lock(&philo->data->lock);
		if (philo->data->finished >= philo->data->philo_num)
			philo->data->dead = 1;
		pthread_mutex_unlock(&philo->data->lock);
		usleep(100);
	}
	return ((void *)0);
}

/*
 * Supervisor thread for each philosopher. It checks if the philosopher
 * has died of starvation or has met the required number of meals.
 */
void	*monitor_philosopher_life(void *philo_pointer)
{
	t_philo	*philosopher;

	philosopher = (t_philo *)philo_pointer;
	while (!simulation_finished(philosopher->data))
	{
		pthread_mutex_lock(&philosopher->lock);
		if (get_current_time_ms() >= philosopher->time_to_die
			&& philosopher->eating == 0)
			print_status_message(DIED, philosopher);
		if (philosopher->data->meals_nb > 0
			&& philosopher->eat_cont >= philosopher->data->meals_nb)
		{
			pthread_mutex_lock(&philosopher->data->lock);
			philosopher->data->finished++;
			philosopher->eat_cont = -1;
			pthread_mutex_unlock(&philosopher->data->lock);
		}
		pthread_mutex_unlock(&philosopher->lock);
		usleep(100);
	}
	return ((void *)0);
}

/*
 * The main routine for each philosopher: an eating, sleeping, and thinking
 * loop. The loop is interrupted when the simulation ends.
 */
void	*philosopher_routine(void *philo_pointer)
{
	t_philo	*philosopher;

	philosopher = (t_philo *)philo_pointer;
	philosopher->time_to_die = philosopher->data->death_time
		+ get_current_time_ms();
	if (pthread_create(&philosopher->t1, NULL, &monitor_philosopher_life,
			(void *)philosopher))
		return ((void *)1);
	while (!simulation_finished(philosopher->data))
	{
		perform_eating_cycle(philosopher);
		print_status_message(THINKING, philosopher);
	}
	if (pthread_join(philosopher->t1, NULL))
		return ((void *)1);
	return ((void *)0);
}

/*
 * Helper function to wait for (join) all threads to complete.
 */
static int	wait_for_threads(t_data *data, pthread_t *monitor_thread)
{
	int	index;

	index = -1;
	while (++index < data->philo_num)
	{
		if (pthread_join(data->tid[index], NULL))
			return (error(JOIN_ERR, data));
	}
	if (data->meals_nb > 0)
	{
		if (pthread_join(*monitor_thread, NULL))
			return (error(JOIN_ERR, data));
	}
	return (0);
}

/*
 * The main function that initializes and launches all threads.
 */
int	initialize_philosopher_threads(t_data *data)
{
	int			index;
	pthread_t	monitor_thread;

	monitor_thread = 0;
	index = -1;
	data->start_time = get_current_time_ms();
	if (data->meals_nb > 0)
	{
		if (pthread_create(&monitor_thread, NULL, &monitor_finished_meals,
				&data->philos[0]))
			return (error(TH_ERR, data));
	}
	while (++index < data->philo_num)
	{
		if (pthread_create(&data->tid[index], NULL, &philosopher_routine,
				&data->philos[index]))
			return (error(TH_ERR, data));
		ft_usleep(1);
	}
	return (wait_for_threads(data, &monitor_thread));
}
