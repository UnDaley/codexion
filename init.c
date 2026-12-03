/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 22:04:44 by mtopal            #+#    #+#             */
/*   Updated: 2026/12/03 18:30:13 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * (sim->n_coders));
	if (!sim->dongles)
		return (1);
	i = 0;
	while (i < sim->n_coders)
	{
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		sim->dongles[i].taken = 0;
		sim->dongles[i].free_at = 0;
		i++;
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * (sim->n_coders));
	if (!sim->coders)
		return (1);
	i = 0;
	while (i < sim->n_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compile_count = 0;
		sim->coders[i].last_compile = sim->start_time;
		pthread_mutex_init(&sim->coders[i].state_mutex, NULL);
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1) % sim->n_coders];
		sim->coders[i].sim = sim;
		i++;
	}
	return (0);
}

int	init_sim(t_sim *sim)
{
	sim->start_time = get_time_ms();
	sim->stop = 0;
	sim->dongles = NULL;
	sim->coders = NULL;
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_mutex_init(&sim->log_mutex, NULL);
	if (init_dongles(sim))
		return (1);
	if (init_coders(sim))
		return (1);
	return (0);
}
