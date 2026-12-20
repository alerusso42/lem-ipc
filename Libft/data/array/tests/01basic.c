/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basic.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:40:39 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/20 14:12:43 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../array.h"

static int	is_even(int *n);
static void	print_n(int *n);

int	main(void)
{
	int	*n;

	array_init(n, 20);
	if (!n)
		return (printf("errore\n"));
	array_push(n, 1);
	array_push(n, 2);
	array_push(n, 3);
	array_exec(n, print_n, is_even);
	array_exec(n, print_n, NULL);
	array_free(n);
}

static int	is_even(int *n)
{
	return (*n % 2);
}

static void	print_n(int *n)
{
	printf("%d", *n);
}
