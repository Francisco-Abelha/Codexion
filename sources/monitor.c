/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:41:21 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/15 18:34:03 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	all_done(t_simulation *sim)
{
	int	i;
	int	required_compiles;

	i = 0;
	required_compiles = sim->rules.number_of_compiles_required;
	while (i < sim->rules.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].compile_info_lock);
		if (sim->coders[i].num_compiles < required_compiles)
		{
			pthread_mutex_unlock(&sim->coders[i].compile_info_lock);
			return (0);
		}
		pthread_mutex_unlock(&sim->coders[i].compile_info_lock);
		i++;
	}
	set_over(sim);
	return (1);
}

void	print_burnout(t_coder *coder)
{
	long	time_stamp;

	pthread_mutex_lock(&coder->simulation->print_lock);
	set_over(coder->simulation);
	time_stamp = get_current_time() - coder->simulation->start_time;
	printf("%ld %d burned out\n", time_stamp, coder->id);
	pthread_mutex_unlock(&coder->simulation->print_lock);
}

int	check_burnout(t_simulation *sim)
{
	int		i;
	int		num_coders;
	long	last_compile;
	long	now;

	num_coders = sim->rules.number_of_coders;
	i = 0;
	now = get_current_time();
	while (i < num_coders)
	{
		pthread_mutex_lock(&sim->coders[i].compile_info_lock);
		last_compile = sim->coders[i].last_compile_start_value;
		pthread_mutex_unlock(&sim->coders[i].compile_info_lock);
		if (now - last_compile > sim->rules.time_to_burnout)
		{
			print_burnout(&sim->coders[i]);
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitor_routine(void *sim)
{
	t_simulation	*my_sim;

	my_sim = (t_simulation *)sim;
	while (1)
	{
		if (all_done(my_sim) || check_burnout(my_sim))
			return (NULL);
		my_usleep(sim, 1);
	}
}
