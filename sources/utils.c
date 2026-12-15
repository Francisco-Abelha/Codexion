/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 20:17:13 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/15 00:03:14 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_current_time(void)
{
	struct timeval	tv;
	long			current_time;

	gettimeofday(&tv, NULL);
	current_time = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	return (current_time);
}

void	my_print(t_coder *coder, char *message)
{
	long	time_stamp;

	pthread_mutex_lock(&coder->simulation->print);
	time_stamp = get_current_time() - coder->simulation->start_time;
	printf("%ld %d %s\n", time_stamp, coder->id, message);
	pthread_mutex_unlock(&coder->simulation->print);
}

void	my_usleep(int milliseconds)
{
	usleep(milliseconds * 1000);
}
