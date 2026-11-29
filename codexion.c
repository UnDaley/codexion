/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:40:43 by mtopal            #+#    #+#             */
/*   Updated: 2026/11/29 19:22:06 by mtopal           ###   ########.fr       */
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
	if (init_sim(&sim))
		return (1);
	printf("coder 1: sol=%p sag=%p\n",
		(void *) sim.coders[0].left, (void *) sim.coders[0].right);
	cleanup_sim(&sim);
	return (0);
}
