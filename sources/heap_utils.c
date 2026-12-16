/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 00:23:11 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/16 00:38:05 by fgoncal2         ###   ########.fr       */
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
		&& heap->entries_array[left].priority_num
		< heap->entries_array[smallest].priority_num)
		smallest = left;
	if (right < heap->size
		&& heap->entries_array[right].priority_num
		< heap->entries_array[smallest].priority_num)
		smallest = right;
	if (smallest != pos)
	{
		swap(&heap->entries_array[pos], &heap->entries_array[smallest]);
		heapify(heap, smallest);
	}
}
