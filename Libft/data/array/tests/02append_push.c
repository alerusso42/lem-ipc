/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   02append_push.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:40:39 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/20 16:15:46 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../array.h"

static void	print_n(int *arr);
static void	erase_mult(int *arr, int mult);

int	main(void)
{
	int	*arr;

	array_init(arr, 20);
	if (!arr)
		return (printf("errore\n"));
	printf("Odd left, Even right\n");
	for (int i = 0; i != 20; i++)
	{
		if (i % 2 == 0)
			array_push(arr, i);
		else
			array_append(arr, i);		
	}
	array_exec(arr, print_n, NULL);
	erase_mult(arr, 5);
	erase_mult(arr, 4);
	erase_mult(arr, 3);
	erase_mult(arr, 2);
	erase_mult(arr, 1);
	array_free(arr);
}

static void	print_n(int *arr)
{
	printf("%d\n", *arr);
}

static void	erase_mult(int *arr, int mult)
{
	printf("Erasing multiple of %d\n", mult);
	for (int i = 0; i != array_getLen(arr); i++)
	{
		if (arr[i] % mult == 0)
		{
			array_erase(arr, i);
			i--;
		}
	}
	array_exec(arr, print_n, NULL);
}
