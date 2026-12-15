/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 23:19:47 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/15 19:29:08 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	coder_cycle(t_coder *coder)
{
	if (waiting_loop(coder) == 0)
		return ;
	my_print(coder, "has taken a dongle");
	my_print(coder, "has taken a dongle");
	pthread_mutex_lock(&coder->compile_info_lock);
	coder->last_compile_start_value = get_current_time();
	pthread_mutex_unlock(&coder->compile_info_lock);
	my_print(coder, "is compiling");
	my_usleep(coder->simulation, coder->simulation->rules.time_to_compile);
	release_both(coder);
	pthread_mutex_lock(&coder->compile_info_lock);
	coder->num_compiles++;
	pthread_mutex_unlock(&coder->compile_info_lock);
	my_print(coder, "is debugging");
	my_usleep(coder->simulation, coder->simulation->rules.time_to_debug);
	my_print(coder, "is refactoring");
	my_usleep(coder->simulation, coder->simulation->rules.time_to_refactor);
}

void	lone_coder(t_coder *coder)
{
	my_print(coder, "has taken a dongle");
	while (!is_over(coder->simulation))
		my_usleep(coder->simulation, 1000);
	return ;
}

void	*routine(void *coder)
{
	t_coder	*my_coder;
	int		required_compiles;

	my_coder = (t_coder *)coder;
	required_compiles = my_coder->simulation->rules.number_of_compiles_required;
	if (my_coder->simulation->rules.number_of_coders == 1)
	{
		lone_coder(my_coder);
		return (NULL);
	}
	while (my_coder->num_compiles < required_compiles
		&& !is_over(my_coder->simulation))
		coder_cycle(my_coder);
	return (NULL);
}
