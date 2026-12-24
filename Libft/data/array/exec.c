/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 13:11:21 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 07:47:33 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "array_private.h"

/**
 * @brief execute function ``func_exec`` for all elements.
 * 		if ``func_test`` != NULL, ``func_exec`` is applied only when an element
 * 		given to ``func_test`` returns a non-zero value.
 * 
 * @param arr {arr<T>}
 * @param func_exec {*	(*)(T*)} - function that accept a ptr to T as parameter
 * @param func_test {int (*)(T*) | NULL} - same. If returns non-zero, func_exec
 * 					is executed on the element. 
 * 
 * example:
 * 
 * *-----------------------------*
 * ```c
void print_number(int *n)
{
  printf("%d|", *n);
}

int is_even(int *n)
{
  return (*n % 2);
}
  
int	main()
{
    int	*numbers;

    array_init(numbers, 2);
    if (!numbers)
        return (1);
	array_push(numbers, 1);
	array_push(numbers, 2);
	array_exec(numbers, print_number, NULL);//prints "1|2|"
	array_exec(numbers, print_number, is_even);//prints "2|"
	array_free(numbers);
}
 * ```
 * *-----------------------------*
 */
void	array_exec(void *arr, void *func_exec, void *func_test)
{
	t_arr_head	*header;
	int64_t		offset;

	if (!arr || !func_exec)
		return ;
	header = array_getHeader(arr);
	for (int i = 0; i != header->len; i++)
	{
		offset = i * header->size;
		if (!func_test || ((ARRAY_CAST1)func_test)(arr + offset, header->other_data) != 0)
			((ARRAY_CAST1)func_exec)(arr + offset, header->other_data);
	}
}
