/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:09:13 by mtopal            #+#    #+#             */
/*   Updated: 2026/12/03 17:05:41 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <limits.h>

# define FIFO 0
# define EDF 1

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	int				taken;
	long			free_at;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	long			last_compile;
	int				compile_count;
	pthread_mutex_t	state_mutex;
	t_dongle		*left;
	t_dongle		*right;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_sim
{
	int				n_coders;
	long			t_burnout;
	long			t_compile;
	long			t_debug;
	long			t_refactor;
	int				n_compiles;
	long			cooldown;
	int				scheduler;
	long			start_time;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor;
}	t_sim;

int		parse_args(int argc, char **argv, t_sim *sim);
long	get_time_ms(void);
void	precise_sleep(long ms);
int		init_sim(t_sim *sim);
void	cleanup_sim(t_sim *sim);
void	log_state(t_coder *coder, char *msg);
int		is_stopped(t_sim *sim);
int		start_coders(t_sim *sim);
#endif
