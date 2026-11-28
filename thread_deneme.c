/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_deneme.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtopal <mtopal@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:43:45 by mtopal            #+#    #+#             */
/*   Updated: 2026/11/28 20:34:45 by mtopal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>

typedef struct s_ortak
{
	int	tekrar;
	int	sayac;
}	t_ortak;
typedef struct s_kisi
{
	int			id;
	pthread_t	thread;
	t_ortak		*ortak;
}	t_kisi;

void	*selam(void *arg)
{
	t_kisi	*k;
	int		j;

	k = (t_kisi *) arg;
	j = 0;
	while (j < k->ortak->tekrar)
	{
		j++;
		k->ortak->sayac++;
	}
	return (NULL);
}

int	main(void)
{
	t_ortak	ortak;
	t_kisi	kisiler[3];
	int		i;

	ortak.sayac = 0;
	ortak.tekrar = 1000000;
	i = 0;
	while (i < 3)
	{
		kisiler[i].id = i + 1;
		kisiler[i].ortak = &ortak;
		pthread_create(&kisiler[i].thread, NULL, selam, &kisiler[i]);
		i++;
	}
	i = 0;
	while (i < 3)
	{
		pthread_join(kisiler[i].thread, NULL);
		i++;
	}
	printf("sayac = %d (beklenen 3000000)\n", ortak.sayac);
	return (0);
}
