/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 19:01:39 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/15 18:19:15 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	join_threads(t_simulation *sim, int i)
{
	int	j;

	j = 0;
	while (j < i)
	{
		pthread_join(sim->coders[j].thread, NULL);
		j++;
	}
}

int	launcher(t_simulation *sim)
{
	int			i;

	sim->start_time = get_current_time();
	i = 0;
	while (i < sim->rules.number_of_coders)
	{
		sim->coders[i].last_compile_start_value = sim->start_time;
		if (pthread_create(&sim->coders[i].thread, NULL,
				routine, &sim->coders[i]) != 0)
		{
			set_over(sim);
			join_threads(sim, i);
			return (0);
		}
		i++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
	{
		set_over(sim);
		join_threads(sim, i);
		return (0);
	}
	pthread_join(sim->monitor, NULL);
	join_threads(sim, i);
	return (1);
}
