/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 23:21:19 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/16 16:01:15 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	lock_the_pair(t_coder *coder)
{
	if (coder->left_dongle < coder->right_dongle)
	{
		pthread_mutex_lock(&coder->left_dongle->lock);
		pthread_mutex_lock(&coder->right_dongle->lock);
	}
	else
	{
		pthread_mutex_lock(&coder->right_dongle->lock);
		pthread_mutex_lock(&coder->left_dongle->lock);
	}
}

void	unlock_the_pair(t_coder *coder)
{
	pthread_mutex_unlock(&coder->left_dongle->lock);
	pthread_mutex_unlock(&coder->right_dongle->lock);
}

int	try_take_both(t_coder *coder)
{
	long	left_release;
	long	right_release;
	t_entry	entry;

	lock_the_pair(coder);
	left_release = get_current_time() - coder->left_dongle->released_at;
	right_release = get_current_time() - coder->right_dongle->released_at;
	if ((coder->left_dongle->taken == 0 && coder->right_dongle->taken == 0)
		&& right_release >= coder->simulation->rules.dongle_cooldown
		&& left_release >= coder->simulation->rules.dongle_cooldown
		&& queue_check(coder))
	{
		coder->left_dongle->taken = 1;
		coder->right_dongle->taken = 1;
		extract_entry(coder->left_dongle->heap, &entry);
		extract_entry(coder->right_dongle->heap, &entry);
		unlock_the_pair(coder);
		return (1);
	}
	unlock_the_pair(coder);
	return (0);
}

void	release_both(t_coder *coder)
{
	long	released_time;

	lock_the_pair(coder);
	coder->left_dongle->taken = 0;
	coder->right_dongle->taken = 0;
	released_time = get_current_time();
	coder->left_dongle->released_at = released_time;
	coder->right_dongle->released_at = released_time;
	unlock_the_pair(coder);
}

int	waiting_loop(t_coder *coder)
{
	join_queues(coder);
	while (!try_take_both(coder))
	{
		if (is_over(coder->simulation))
			return (0);
		my_usleep(coder->simulation, 1);
	}
	return (1);
}
