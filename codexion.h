/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:09:13 by mtopal            #+#    #+#             */
/*   Updated: 2026/11/28 20:21:50 by mtopal           ###   ########.fr       */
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

typedef struct s_sim
{
	int		n_coders;
	long	t_burnout;
	long	t_compile;
	long	t_debug;
	long	t_refactor;
	int		n_compiles;
	long	cooldown;
	int		scheduler;
}	t_sim;

int		parse_args(int argc, char **argv, t_sim *sim);
long	get_time_ms(void);
void	precise_sleep(long ms);

#endif
