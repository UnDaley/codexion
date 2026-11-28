/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:40:43 by mtopal            #+#    #+#             */
/*   Updated: 2026/11/28 21:55:22 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;

	if (parse_args(argc, argv, &sim))
	{
		printf("Error: invalid arguments\n");
		return (1);
	}
	printf("coders=%d burnout=%ld scheduler=%d\n",
		sim.n_coders, sim.t_burnout, sim.scheduler);
	long	start;

	start = get_time_ms();
	precise_sleep(200);
	printf("gecen sure: %ld ms\n", get_time_ms() - start);
	return (0);
}
