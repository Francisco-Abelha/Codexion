/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 23:18:16 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/16 00:33:47 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_heap(t_heap *heap)
{
	free(heap->entries_array);
	free(heap);
}

void	swap(t_entry *entry_a, t_entry *entry_b)
{
	t_entry	coder_temp;

	coder_temp = *entry_a;
	*entry_a = *entry_b;
	*entry_b = coder_temp;
}

t_heap	*create_heap(int capacity)
{
	t_heap	*heap;

	heap = (t_heap *)malloc(sizeof(t_heap));
	if (!heap)
		return (NULL);
	heap->size = 0;
	heap->capacity = capacity;
	heap->entries_array = (t_entry *)malloc(capacity * sizeof(t_entry));
	if (!heap->entries_array)
		return (free(heap), NULL);
	return (heap);
}

int	add_entry(t_heap *heap, t_entry *entry)
{
	int	i;

	if (heap->size == heap->capacity)
		return (0);
	heap->size++;
	i = heap->size - 1;
	heap->entries_array[i] = *entry;
	while (i != 0
		&& heap->entries_array[(i - 1) / 2].priority_num
		> heap->entries_array[i].priority_num)
	{
		swap(&heap->entries_array[i], &heap->entries_array[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
	return (1);
}

int	extract_entry(t_heap *heap, t_entry *entry)
{
	t_entry	root;

	if (heap->size <= 0)
		return (0);
	if (heap->size == 1)
	{
		heap->size--;
		*entry = heap->entries_array[0];
		return (1);
	}
	root = heap->entries_array[0];
	heap->entries_array[0] = heap->entries_array[heap->size - 1];
	heap->size--;
	heapify(heap, 0);
	*entry = root;
	return (1);
}
