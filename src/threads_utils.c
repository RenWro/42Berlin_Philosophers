/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 22:10:24 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:43 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/philosophers.h"

/*
 * Thread-safe helper function to check if the simulation has ended.
 * This prevents race conditions when reading the 'dead' flag.
 */
int	simulation_finished(t_data *data)
{
	pthread_mutex_lock(&data->lock);
	if (data->dead)
	{
		pthread_mutex_unlock(&data->lock);
		return (1);
	}
	pthread_mutex_unlock(&data->lock);
	return (0);
}
