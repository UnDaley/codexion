/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:28:28 by mtopal            #+#    #+#             */
/*   Updated: 2026/12/02 13:36:17 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_coder *coder, char *msg)
{
	pthread_mutex_lock(&coder->sim->log_mutex);
	if (!is_stopped(coder->sim))
		printf("%ld %d %s\n", get_time_ms() - (coder->sim->start_time),
			coder->id, msg);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}

int	is_stopped(t_sim *sim)
{
	int	value;

	pthread_mutex_lock(&sim->stop_mutex);
	value = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (value);
}
