/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 20:04:20 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/16 16:35:58 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <sys/time.h>
# include <unistd.h>
# include <pthread.h>

typedef struct s_simulation	t_simulation;
typedef struct s_heap		t_heap;

typedef struct s_args
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}	t_args;

typedef struct s_dongle
{
	int				taken;
	long			released_at;
	long			fifo_counter;
	pthread_mutex_t	lock;
	t_heap			*heap;
}	t_dongle;

typedef struct s_coder
{
	pthread_t		thread;
	int				id;
	int				num_compiles;
	long			last_compile_start_value;
	pthread_mutex_t	compile_info_lock;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	t_simulation	*simulation;
}	t_coder;

typedef struct s_simulation
{
	t_args			rules;
	long			start_time;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_mutex_t	print_lock;
	int				sim_over_bool;
	pthread_mutex_t	sim_over_lock;
	pthread_t		monitor;
}	t_simulation;

typedef struct s_entry
{
	t_coder			*coder;
	long			priority_num;
}	t_entry;

typedef struct s_heap
{
	t_entry			*entries_array;
	int				size;
	int				capacity;
}	t_heap;

int		parse_args(t_args *args, char **argv);
int		check_scheduler(char *scheduler);
int		to_int(char *s, int *out);
int		print_error(char *msg);
long	get_current_time(void);
int		init_dongles(t_simulation *sim);
int		init_coders(t_simulation *sim);
void	destroy_dongles(t_simulation *sim, int count);
void	destroy_coders(t_simulation *sim, int count);
void	cleanup(t_simulation *sim);
void	destroy_shared(t_simulation *sim);
int		init_simulation(t_simulation *sim);
int		launcher(t_simulation *sim);
void	*routine(void *coder);
void	my_print(t_coder *coder, char *message);
void	my_usleep(t_simulation*sim, int milliseconds);
void	lock_the_pair(t_coder *coder);
void	unlock_the_pair(t_coder *coder);
int		try_take_both(t_coder *coder);
void	release_both(t_coder *coder);
int		waiting_loop(t_coder *coder);
int		is_over(t_simulation *sim);
void	set_over(t_simulation *sim);
int		all_done(t_simulation *sim);
void	print_burnout(t_coder *coder);
int		check_burnout(t_simulation *sim);
void	*monitor_routine(void *sim);
void	lone_coder(t_coder *coder);
//heap.c
void	swap(t_entry *entry_a, t_entry *entry_b);
t_heap	*create_heap(int capacity);
int		add_entry(t_heap *heap, t_entry *entry);
int		extract_entry(t_heap *heap, t_entry *entry);
void	free_heap(t_heap *heap);
//heap_utils.c
void	heapify(t_heap *heap, int pos);
int		peek_heap(t_heap *heap, t_entry *entry);
//queue.c
long	get_priority(t_coder *coder, t_dongle *dongle);
void	join_queues(t_coder *coder);
int		queue_check(t_coder *coder);
int		comes_before(t_entry *entry_a, t_entry *entry_b);

#endif