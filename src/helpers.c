/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rwrobles <rwrobles@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 06:50:13 by rwrobles          #+#    #+#             */
/*   Updated: 2025/08/15 22:17:40 by rwrobles         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib/philosophers.h"
/*
 * Checks whether a character exists within a given string.
 */
bool	character_in_string(char c, char *str)
{
	while (*str)
	{
		if (*str == c)
			return (true);
		str++;
	}
	return (false);
}

/*
 * Converts a numeric string into a long integer.
 * Handles optional sign and skips whitespace.
 */
long	convert_string_to_long(const char *str)
{
	int		sign;
	long	result;

	while (character_in_string(*(char *)str, "\t\n\v\f\r "))
		str++;
	sign = 1;
	if (*str == '-')
		sign = -1;
	if (*str == '-' || *str == '+')
		str++;
	result = 0;
	while (*str >= '0' && *str <= '9')
	{
		if (result * 10 < 0)
			return (-1);
		result = result * 10 + (*str - '0');
		str++;
	}
	return (result * sign);
}

/*
 * Validates if all CLI arguments are numeric.
 */
int	validate_input(char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (argv[i])
	{
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] == ' ')
			{
				j++;
				continue ;
			}
			if (argv[i][j] < '0' || argv[i][j] > '9')
				return (error(ERR_IN_1, NULL));
			j++;
		}
		i++;
	}
	return (0);
}

/*
 * Custom usleep that checks elapsed time to provide more accurate timing.
 */
int	ft_usleep(uint64_t time)
{
	uint64_t	start;

	start = get_current_time_ms();
	while ((get_current_time_ms() - start) < time)
		usleep(time / 10);
	return (0);
}

/*
 * Compares two strings. Returns 0 if they are equal.
 */
int	compare_strings(char *s1, char *s2)
{
	while (*s1 != '\0' && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return (*(char *)s1 - *(char *)s2);
}
