/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 13:39:45 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/16 15:36:46 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_priority(t_coder *coder, t_dongle *dongle)
{
	char	*scheduler;
	long	last_compile;
	long	deadline;

	scheduler = coder->simulation->rules.scheduler;
	if (strcmp(scheduler, "fifo") == 0)
	{
		dongle->fifo_counter++;
		return (dongle->fifo_counter - 1);
	}
	else
	{
		pthread_mutex_lock(&coder->compile_info_lock);
		last_compile = coder->last_compile_start_value;
		pthread_mutex_unlock(&coder->compile_info_lock);
		deadline = last_compile + coder->simulation->rules.time_to_burnout;
		return (deadline);
	}
}

void	join_queues(t_coder *coder)
{
	long	left_priority;
	long	right_priority;
	t_entry	left_entry;
	t_entry	right_entry;

	lock_the_pair(coder);
	left_priority = get_priority(coder, coder->left_dongle);
	right_priority = get_priority(coder, coder->right_dongle);
	left_entry.priority_num = left_priority;
	left_entry.coder = coder;
	right_entry.priority_num = right_priority;
	right_entry.coder = coder;
	if (!add_entry(coder->left_dongle->heap, &left_entry)
		|| !add_entry(coder->right_dongle->heap, &right_entry))
		return (unlock_the_pair(coder));
	unlock_the_pair(coder);
}

int	queue_check(t_coder *coder)
{
	t_entry	left_entry;
	t_entry	right_entry;

	if (!peek_heap(coder->left_dongle->heap, &left_entry))
		return (0);
	if (left_entry.coder != coder)
		return (0);
	if (!peek_heap(coder->right_dongle->heap, &right_entry))
		return (0);
	if (right_entry.coder != coder)
		return (0);
	return (1);
}
