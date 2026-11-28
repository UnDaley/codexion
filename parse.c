/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:13:34 by mtopal            #+#    #+#             */
/*   Updated: 2026/11/28 20:10:29 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_number(char *s)
{
	int	i;

	if (!s[0])
		return (0);
	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static long	to_long(char *s)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	while (s[i])
	{
		result = (result * 10) + (s[i] - '0');
		if (result > INT_MAX)
			return (-1);
		i++;
	}
	return (result);
}

static int	ft_strcmp(char *a, char *b)
{
	int	i;

	i = 0;
	while (a[i] && a[i] == b[i])
		i++;
	return ((unsigned char) a[i] - (unsigned char) b[i]);
}

static int	parse_scheduler(char *s, t_sim *sim)
{
	if (ft_strcmp(s, "fifo") == 0)
		sim->scheduler = FIFO;
	else if (ft_strcmp(s, "edf") == 0)
		sim->scheduler = EDF;
	else
		return (1);
	return (0);
}

int	parse_args(int ac, char **av, t_sim *sim)
{
	long	v[7];
	int		i;

	if (ac != 9)
		return (1);
	i = 0;
	while (i <= 6)
	{
		if (is_number(av[i + 1]) != 1 || to_long(av[1 + i]) < 0)
			return (1);
		v[i] = to_long(av[i + 1]);
		i++;
	}
	if (v[0] < 1)
		return (1);
	sim->n_coders = v[0];
	sim->t_burnout = v[1];
	sim->t_compile = v[2];
	sim->t_debug = v[3];
	sim->t_refactor = v[4];
	sim->n_compiles = v[5];
	sim->cooldown = v[6];
	return (parse_scheduler(av[8], sim));
}
