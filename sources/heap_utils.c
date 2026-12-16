/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 00:23:11 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/16 16:42:24 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	heapify(t_heap *heap, int pos)
{
	int	smallest;
	int	left;
	int	right;

	smallest = pos;
	left = 2 * pos + 1;
	right = 2 * pos + 2;
	if (left < heap->size
		&& comes_before(&heap->entries_array[left],
			&heap->entries_array[smallest]))
		smallest = left;
	if (right < heap->size
		&& comes_before(&heap->entries_array[right],
			&heap->entries_array[smallest]))
		smallest = right;
	if (smallest != pos)
	{
		swap(&heap->entries_array[pos], &heap->entries_array[smallest]);
		heapify(heap, smallest);
	}
}

int	peek_heap(t_heap *heap, t_entry *entry)
{
	if (heap == NULL || heap->entries_array == NULL
		|| heap->size == 0 || entry == NULL)
		return (0);
	*entry = heap->entries_array[0];
	return (1);
}

int	comes_before(t_entry *entry_a, t_entry *entry_b)
{
	if (entry_a->priority_num == entry_b->priority_num)
	{
		if ((entry_a->coder->id % 2 == 0) != (entry_b->coder->id % 2 == 0))
			return (entry_a->coder->id % 2 != 0);
		return (entry_a->coder->id < entry_b->coder->id);
	}
	return (entry_a->priority_num < entry_b->priority_num);
}
