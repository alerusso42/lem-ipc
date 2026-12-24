/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 14:43:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 09:46:13 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "array_private.h"

/**
 * @brief returns the index of the first element in the array that, given to
 * 			the function ``func_find``, makes it return a non-zero value.
 * 
 * @param arr {Arr<T>} 
 * @param func_find {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. If returns non-zero, the element is considered found.
 * @return {int64_t | -1} the index of the value, -1 if not found.
 */
int64_t	array_find(void *arr, void *func_find)
{
	t_arr_head	*header;
	int64_t		offset;

	header = array_getHeader(arr);
	if (!header || !func_find)
		return (-1);
	for (int64_t i = 0; i != header->len; i++)
	{
		offset = i * header->size;
		if (((ARRAY_CAST1)func_find)(arr + offset, header->other_data) != 0)
			return (i);
	}
	return (-1);
}

/**
 * @brief returns the index of the last element in the array that, given to
 * 			the function ``func_find``, makes it return a non-zero value.
 * 
 * rfind stands for "reverse find".
 * 
 * @param arr {Arr<T>} 
 * @param func_find {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. If returns non-zero, the element is considered found.
 * @return {int64_t | -1} the index of the value, -1 if not found.
 */
int64_t	array_rfind(void *arr, void *func_find)
{
	t_arr_head	*header;
	int64_t		offset;

	header = array_getHeader(arr);
	if (!header || !func_find)
		return (-1);
	for (int64_t i = header->len - 1; i > 0; i--)
	{
		offset = i * header->size;
		if (((ARRAY_CAST1)func_find)(arr + offset, header->other_data) != 0)
			return (i);
	}
	return (-1);
}

/**
 * @brief returns the index of the first element in the array AFTER I 
 *			that, given to the function ``func_find``, 
 *			makes it return a non-zero value.
 * 
 * @param arr {Arr<T>} 
 * @param func_find {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. If returns non-zero, the element is considered found.
 * @return {int64_t | -1} the index of the value, -1 if not found.
 */
int64_t	arrayIter_find(void *arr, void *func_find)
{
	t_arr_head	*header;
	int64_t		offset;

	header = array_getHeader(arr);
	if (!header || !func_find || header->i == -1)
		return (-1);
	for (int64_t i = header->i; i != header->len; i++)
	{
		offset = i * header->size;
		if (((ARRAY_CAST1)func_find)(arr + offset, header->other_data) != 0)
			return (arrayIter_setIdx(arr, i), header->i);
	}
	return (arrayIter_setIdx(arr, -1), -1);
}

/**
 * @brief returns the ptr of the first element in the array that, given to
 * 			the function ``func_find``, makes it return a non-zero value.
 * 
 * @param arr {Arr<T>} 
 * @param func_find {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. If returns non-zero, the element is considered found.
 * @return {T* | NULL} the ptr of the value or NULL, if not found.
 */
void	*array_findPtr(void *arr, void *func_find)
{
	int64_t	idx;

	idx = array_find(arr, func_find);
	if (idx == -1)
		return (NULL);
	return (arr + (idx * array_getHeader(arr)->size));
}

/**
 * @brief returns the ptr of the last element in the array that, given to
 * 			the function ``func_find``, makes it return a non-zero value.
 * 
 * @param arr {Arr<T>} 
 * @param func_find {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. If returns non-zero, the element is considered found.
 * @return {T* | NULL} the ptr of the value or NULL, if not found.
 */
void	*array_rfindPtr(void *arr, void *func_find)
{
	int64_t	idx;

	idx = array_rfind(arr, func_find);
	if (idx == -1)
		return (NULL);
	return (arr + (idx * array_getHeader(arr)->size));
}

/**
 * @brief returns the ptr of the first element AFTER I that, given to
 * 			the function ``func_find``, makes it return a non-zero value.
 * 
 * @param arr {Arr<T>} 
 * @param func_find {int (*)(T*)} - function that accept a ptr to T as parameter
 * 					. If returns non-zero, the element is considered found.
 * @return {T* | NULL} the ptr of the value or NULL, if not found.
 */
void	*arrayIter_findPtr(void *arr, void *func_find)
{
	if (!array_getHeader(arr))
		return (NULL);
	arrayIter_setIdx(arr, arrayIter_find(arr, func_find));
	if (arrayIter_getIdx(arr) == -1)
		return (NULL);
	return (arr + (arrayIter_getIdx(arr) * array_getHeader(arr)->size));
}
