/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 19:34:47 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/25 04:02:37 by alerusso42       ###   ########.fr       */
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
	void	*other_data;
	void	**ptr_self;//ptr to this array address. Updated automatically.	
	int32_t	size;
	int8_t	error_idx;
}		t_arr_head;

//SECTION - functions prototypes

int		array_reserve(void *arr, int64_t size);
void	array_exec(void *arr, void *func_exec, void *func_test);
void	array_sort(void *arr, void *func_cmp);
int64_t	array_find(void *arr, void *func_find);
int64_t	array_rfind(void *arr, void *func_find);
int64_t	arrayIter_find(void *arr, void *func_find);
void	*array_findPtr(void *arr, void *func_find);
void	*array_rfindPtr(void *arr, void *func_find);
void	*arrayIter_findPtr(void *arr, void *func_find);
int64_t	array_best(void *arr, void *func_best, int best_value);
void	*array_bestPtr(void *arr, void *func_best, int best_value);

#endif