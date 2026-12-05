/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compare.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:56:40 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/05 16:50:35 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>

int64_t	ft_max(int64_t x, int64_t y)
{
	return (x > y ? x : y);
}

int64_t	ft_max3(int64_t x, int64_t y, int64_t z)
{
	int	n;

	n = x > y ? x : y;
	n = n > z ? n : z;
	return (n);
}

int64_t	ft_min(int64_t x, int64_t y)
{
	return (x < y ? x : y);
}

int64_t	ft_min3(int64_t x, int64_t y, int64_t z)
{
	int	n;

	n = x < y ? x : y;
	n = n < z ? n : z;
	return (n);
}

/**
 * @brief compares the elements of an int array, using the passed cmp function.
 * 		if cmp is NULL, the lowest number index is returned.
 * 
 * @param array {int []} array
 * @param size {int64_t} size of the array 
 * @param cmp {int(*)(int, int)} OPTIONAL function used to compare the values.
 * 		a positive/zero number means that the first value is the best;
 * 		a negative one that the second is the best.
 * @return int the index of the selected number, or -1 with invalid array/size.
 */
int	ft_array_cmp(int array[], int64_t size, int(*cmp)(int, int))
{
	int	i;
	int	best_idx;

	if (!array || size < 0)
		return (-1);
	best_idx = 0;
	i = 0;
	while (i != size)
	{
		if (best_idx == i)
			continue ;
		if (!cmp && array[i] < array[best_idx])
			best_idx = i;
		else if (cmp && cmp(array[i], array[best_idx] < 0))
			best_idx = i;
		i++;
	}
	return (best_idx);
}
