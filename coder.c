/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:27:47 by mtopal            #+#    #+#             */
/*   Updated: 2026/12/03 18:37:02 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	while (coder->compile_count < coder->sim->n_compiles)
	{
		pthread_mutex_lock(&coder->state_mutex);
		coder->last_compile = get_time_ms();
		pthread_mutex_unlock(&coder->state_mutex);
		log_state(coder, "is compiling");
		precise_sleep(coder->sim->t_compile);
		pthread_mutex_lock(&coder->state_mutex);
		coder->compile_count++;
		pthread_mutex_unlock(&coder->state_mutex);
		log_state(coder, "is debugging");
		precise_sleep(coder->sim->t_debug);
		log_state(coder, "is refactoring");
		precise_sleep(coder->sim->t_refactor);
	}
	return (NULL);
}

int	start_coders(t_sim *sim)
{
	int	i;
	int	created;

	i = 0;
	while (i < sim->n_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]))
			break ;
		i++;
	}
	created = i;
	i = 0;
	while (i < created)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	return (created != sim->n_coders);
}
