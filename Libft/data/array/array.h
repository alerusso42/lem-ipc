/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 19:34:47 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/20 16:07:06 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_H
# define ARRAY_H
# include "../../libft.h"
# include "array_generic_func.h"

typedef struct s_arr_head
{
	int64_t	len;
	int64_t	capacity;
	int64_t	i;
	void	(*elem_destructor)(void *);
	int32_t	size;
	int16_t	flags;
	int8_t	error_idx;
}		t_arr_head;

enum e_arrayError
{
	E_ARR_NONE,
	E_ARR_PARAM,
	E_ARR_NPOS,
	E_ARR_HANDLE,
	E_ARR_FATAL,
	E_NUM
};

//SECTION - functions prototypes

int		array_reserve(void *arr, int64_t size);
void	array_exec(void *arr, void *func_exec, void *func_test);
void	array_sort(void *arr, void *func_cmp);

#endif