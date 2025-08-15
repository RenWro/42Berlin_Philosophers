/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 06:29:58 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:42 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/philosophers.h"

/*
 * Returns the current timestamp in milliseconds.
 * If gettimeofday fails, it prints an error message.
 */
uint64_t	get_current_time_ms(void)
{
	struct timeval	current_time;

	if (gettimeofday(&current_time, NULL))
		return (error("gettimeofday() FAILURE\n", NULL));
	return ((current_time.tv_sec * (uint64_t)1000)
		+ (current_time.tv_usec / 1000));
}

/*
 * Logs a message related to the philosopher's actions.
 * Handles synchronization and stops logging after a philosopher dies.
 */
void	print_status_message(char *message, t_philo *philosopher)
{
	uint64_t	timestamp;

	pthread_mutex_lock(&philosopher->data->write);
	timestamp = get_current_time_ms() - philosopher->data->start_time;
	if (compare_strings(DIED, message) == 0 && philosopher->data->dead == 0)
	{
		printf("%llu %d %s\n",
			(unsigned long long)timestamp, philosopher->id, message);
		philosopher->data->dead = 1;
	}
	if (philosopher->data->dead == 0)
		printf("%llu %d %s\n",
			(unsigned long long)timestamp, philosopher->id, message);
	pthread_mutex_unlock(&philosopher->data->write);
}

/*
 * Locks the philosopher's forks in a fixed order and logs the action.
 */
void	lock_forks(t_philo *philosopher)
{
	pthread_mutex_lock(philosopher->r_fork);
	print_status_message(TAKE_FORKS, philosopher);
	pthread_mutex_lock(philosopher->l_fork);
	print_status_message(TAKE_FORKS, philosopher);
}

/*
 * Unlocks the philosopher's forks and logs the sleeping action.
 */
void	unlock_forks_and_sleep(t_philo *philosopher)
{
	pthread_mutex_unlock(philosopher->l_fork);
	pthread_mutex_unlock(philosopher->r_fork);
	print_status_message(SLEEPING, philosopher);
	ft_usleep(philosopher->data->sleep_time);
}

/*
 * Executes the eating behavior for a philosopher.
 */
void	perform_eating_cycle(t_philo *philosopher)
{
	lock_forks(philosopher);
	pthread_mutex_lock(&philosopher->lock);
	philosopher->eating = 1;
	philosopher->time_to_die = get_current_time_ms()
		+ philosopher->data->death_time;
	print_status_message(EATING, philosopher);
	philosopher->eat_cont++;
	ft_usleep(philosopher->data->eat_time);
	philosopher->eating = 0;
	pthread_mutex_unlock(&philosopher->lock);
	unlock_forks_and_sleep(philosopher);
}
