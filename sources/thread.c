/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 19:01:39 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/14 22:42:23 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*routine(void	*coder)
{
	t_coder	*my_coder;

	my_coder = (t_coder *)coder;
	my_print(my_coder, "is compiling");
	return (NULL);
}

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
	int			n;
	int			i;

	n = sim->rules.number_of_coders;
	sim->start_time = get_current_time();
	i = 0;
	while (i < n)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				routine, &sim->coders[i]) != 0)
		{
			join_threads(sim, i);
			return (0);
		}
		i++;
	}
	join_threads(sim, i);
	return (1);
}
