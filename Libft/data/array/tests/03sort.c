/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   03sort.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:05:55 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/20 16:34:01 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../array.h"

#define START (1 << 15)

static void	print_n(int *arr);
static int	cmp(int *x, int *y);

int	main(void)
{
	int	*arr;

	(void)cmp;
	array_init(arr, 20);
	if (!arr)
		return (printf("errore\n"));
	printf("Odd left, Even right\n");
	for (int i = 0; i != START; i++)
	{
		if (i % 2 == 0)
			array_push(arr, i);
		else
			array_append(arr, i);		
	}
	printf("before sort:\n");
	array_exec(arr, print_n, NULL);
	array_sort(arr, cmp);
	printf("after sort:\n");
	array_exec(arr, print_n, NULL);
	array_free(arr);
}

static void	print_n(int *arr)
{
	printf("%d\n", *arr);
}

static int	cmp(int *x, int *y)
{
	return (*x - *y);
}
