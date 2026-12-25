/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_manage.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 08:39:03 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/25 04:04:11 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "array_private.h"

/**
 * @brief increase array space if size > array::capacity. Else, does nothing.
 *  
 * @param ptr {&arr} - the address of the array 
 * @param size {int64_t} - the new capacity of the array
 * @return {int} - 0 if succeed, else it's an allocation error.
 */
int	array_reserve(void *ptr, int64_t size)
{
	t_arr_head	*header;
	int64_t		new_capacity;

	if (!ptr)
		return (0);
	header = array_getHeader(*(void **)ptr);
	if (header->capacity >= size)
		return (0);
	new_capacity = (((double)header->capacity * 1.5) + 0.5);
	if (header->capacity < 2 || new_capacity < size)
		new_capacity = size;
	header = realloc(header, ((new_capacity + 1) * header->size) + sizeof(t_arr_head));
	if (!header)
	{
		header = array_getHeader(*(void **)ptr);
		header->error_idx = E_ARR_FATAL;
		return (E_ARR_FATAL);
	}
	if (header->ptr_self)
		*header->ptr_self = header + 1;
	*(void **)ptr = header + 1;
	header->capacity = new_capacity;
	return (0);	
}
