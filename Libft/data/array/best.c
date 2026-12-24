/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   best.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 14:43:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 07:48:47 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "array_private.h"

static inline int64_t	_result(void *val, void *f, int best_value, void *dt);

/**
 * @brief returns the index of the element in the array that, given to
 * 			the function ``func_find``, makes it return the nearest value to
 * 			``best_value``.
 * 
 * @param arr {Arr<T>} 
 * @param func_best {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. The return value is compared to ``best_value``
 * @return {int64_t | -1} the index of the value, or -1 if
 * 							 (!arr || !func_best || arr size == 0)
 */
int64_t	array_best(void *arr, void *func_best, int best_value)
{
	t_arr_head	*header;
	int64_t		best_idx;
	int64_t		best_val;
	int64_t		curr_val;
	int64_t		offset;

	header = array_getHeader(arr);
	if (!header || !func_best || header->len == 0)
		return (-1);
	best_val = _result(arr, func_best, best_value, header->other_data);
	best_idx = 0;
	for (int64_t i = 1; i != header->len; i++)
	{
		offset = i * header->size;
		curr_val = _result(arr + offset, func_best, best_value, header->other_data);
		if (curr_val < best_val)
		{
			best_val = curr_val;
			best_idx = i;
		}
	}
	return (best_idx);
}

/**
 * @brief returns the ptr of the element in the array that, given to
 * 			the function ``func_find``, makes it return the nearest value to
 * 			``best_value``.
 * 
 * @param arr {Arr<T>} 
 * @param func_best {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. The return value is compared to ``best_value``
 * @return {T* | NULL} the value ptr, or NULL if
 * 							 (!arr || !func_best || arr size == 0)
 */
void	*array_bestPtr(void *arr, void *func_best, int best_value)
{
	int64_t	idx;

	idx = array_best(arr, func_best, best_value);
	if (idx == -1)
		return (NULL);
	return (arr + (idx * array_getHeader(arr)->size));
}

static inline int64_t	_result(void *val, void *f, int best_value, void *dt)
{
	int64_t	v;

	v = (int64_t)best_value - ((ARRAY_CAST1)f)(val, dt);
	return (v > 0 ? v : -v);
}
