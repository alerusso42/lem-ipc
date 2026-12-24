/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 15:13:55 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 10:00:44 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "array_private.h"

// static int	_default_sort(t_arr_head *header, void *x, void *y);

//TODO - use a real sorting algorythm, this is just a placeholder
/**
 * @brief sorts all elements in the array, using func_cmp if provided.
 * 			func_cmp must return an integer. 
 * The swap is performed when, comparing ``a`` with ``b``, cmp(a, b) < 0.
 * 
 * If the function is not provided, elements are sorted in 
 * ascending ascii order and compared as chars.
 * 
 * @param arr {arr<T>}
 * @param func_cmp {int (*)(T*, T*) | NULL}
 */
void	array_sort(void *arr, void *func_cmp)
{
	t_arr_head	*header;
	void		*elem1;
	void		*elem2;
	void		*tmp;

	if (!arr)
		return ;
	header = array_getHeader(arr);
	tmp = arr + (header->capacity * header->size);
	for (int i = 0; i != array_getHeader(arr)->len; i++)
	{
		elem1 = arr + (i * header->size);
		for (int j = 0; j != array_getHeader(arr)->len; j++)
		{
			elem2 = arr + (j * header->size);
			if ((!func_cmp && ARR_MEMCMP(elem1, elem2, header->size) < 0) || \
			(func_cmp && ((ARRAY_CAST2)func_cmp)(elem1, elem2, header->other_data) < 0))
			{
				ARR_MEMCPY(tmp, elem1, header->size);
				ARR_MEMCPY(elem1, elem2, header->size);
				ARR_MEMCPY(elem2, tmp, header->size);
			}
		}
	}
}
