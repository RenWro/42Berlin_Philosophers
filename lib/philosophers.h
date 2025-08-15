/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 21:56:41 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:46 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <stdint.h>
# include <pthread.h>
# include <sys/time.h>

// Error messages
# define ALLOC_ERR_1 "ERROR WHILE ALLOCATING THREADS IDs"
# define ALLOC_ERR_2 "ERROR WHILE ALLOCATING FORKS"
# define ALLOC_ERR_3 "ERROR WHILE ALLOCATING PHILOS"
# define ERR_IN_1     "INVALID INPUT CHARACTER"
# define ERR_IN_2     "INVALID INPUT VALUES"
# define TH_ERR       "ERROR WHILE CREATING THREADS"
# define JOIN_ERR     "ERROR WHILE JOINING THREADS"
# define INIT_ERR_1   "ERROR WHILE INIT FORKS"
# define TIME_ERR     "UNABLE TO RETRIEVE UTC"

// Philosopher messages
# define TAKE_FORKS   "has taken a fork"
# define THINKING     "is thinking"
# define SLEEPING     "is sleeping"
# define EATING       "is eating"
# define DIED         "died"

struct	s_data;

typedef struct s_philo
{
	struct s_data	*data;
	pthread_t		t1;
	int				id;
	int				eat_cont;
	int				status;
	int				eating;
	uint64_t		time_to_die;
	pthread_mutex_t	lock;
	pthread_mutex_t	*r_fork;
	pthread_mutex_t	*l_fork;
}	t_philo;

typedef struct s_data
{
	pthread_t			*tid;
	int					philo_num;
	int					meals_nb;
	int					meal_target;
	int					dead;
	int					finished;
	t_philo				*philos;
	uint64_t			death_time;
	uint64_t			eat_time;
	uint64_t			sleep_time;
	uint64_t			start_time;
	pthread_mutex_t		*forks;
	pthread_mutex_t		lock;
	pthread_mutex_t		write;
}	t_data;

// Initialization
int			init(t_data *data, char **argv, int argc);
int			initialize_philosopher_threads(t_data *data);

// Lifecycle
void		perform_eating_cycle(t_philo *philo);
void		print_status_message(char *message, t_philo *philo);
uint64_t	get_current_time_ms(void);

// Threads
void		*philosopher_routine(void *philo_pointer);
void		*monitor_philosopher_life(void *philo_pointer);
void		*monitor_finished_meals(void *data_pointer);
int			simulation_finished(t_data *data);

// Helpers
bool		character_in_string(char c, char *str);
long		convert_string_to_long(const char *str);
int			validate_input(char **argv);
int			ft_usleep(uint64_t time);
int			compare_strings(char *s1, char *s2);

// Error & Cleanup
int			error(char *str, t_data *data);
void		ft_exit(t_data *data);

#endif