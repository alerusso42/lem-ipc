/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_generic_func.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:15:31 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/23 17:17:19 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_GENERIC_FUNC_H
# define ARRAY_GENERIC_FUNC_H
#include "array.h"
#include <string.h>

/**
 * @brief returns the header related to the array.
 * 
 * @return {t_arr_head *} ptr to the array data header	
 */
#define array_getHeader(arr)	\
(arr == NULL ? NULL : ((t_arr_head *)(((void *)arr) - sizeof(t_arr_head))))

/**
 * @brief initialize the array with nmemb initial capacity.
 * 
 * on success, array ptr will be initializated. Else, it will be set to NULL.
 * 
 * @param {arr<T>} 
 * @param {int64_t} - number of elements to allocate 
 */
#define array_init(arr, nmemb_start)\
	do\
	{\
		t_arr_head	*header;\
		int64_t		size;\
		uint64_t	nmemb;\
\
		arr = NULL;\
		nmemb = nmemb_start + 1;\
		size = nmemb * sizeof(*arr);\
		if (size >= 0 && size / sizeof(*arr) == nmemb)\
		{\
			header = malloc((nmemb * sizeof(*arr)) + sizeof(t_arr_head));\
			if (header != NULL)\
			{\
				memset(header, '\0', sizeof(t_arr_head));\
				header->capacity = nmemb_start;\
				header->size = sizeof(*arr);\
				arr = (void *)(header + 1);\
			}\
		}\
	}\
	while (0)\

/**
 * @brief free the array.
 * 
 * @param {arr<T>} 
 */
#define array_free(arr)\
	do\
	{\
		if (arr && array_getHeader(arr)->elem_destructor)\
		{\
			for (int ___i = 0; ___i != array_getHeader(arr)->len; ___i++)\
				array_getHeader(arr)->elem_destructor(&arr[___i]);\
		}\
		free(array_getHeader(arr));\
		arr = NULL;\
	}\
	while (0)\

/**
 * @brief Get the length of the array.
 * 
 * @param arr {arr<T>}
 * @return {int64_t} - the length
 */
#define array_getLen(arr)	arr == NULL ? 0 : array_getHeader(arr)->len

/**
 * @brief Get the capacity of the array.
 * 
 * @param arr {arr<T>}
 * @return {int64_t} - the capacity
 */
#define array_getCapacity(arr)	arr == NULL ? 0 : array_getHeader(arr)->capacity

/**
 * @brief Set the destructor used when an element is removed from the array.
 * 			By default, this destructor is NULL.
 * 
 * @param arr {arr<T>}
 * @param des {* (*)(T*) | NULL} - function that frees the elements
 */
#define array_setDestructor(arr, des)	if (arr){array_getHeader(arr)->elem_destructor = des}

/**
 * @brief Set a ptr to optional data to pass to function.
 * 			By default, this ptr is NULL.
 * 
 * when set, this ptr will be given to the function given to the user as a 
 * parameter. Example:
 * 
 * ```c
 * array_find(arr, func_find)//func_find receives  
 * ``` 
 * 
 * @param arr {arr<T>}
 * @param data {*} - ptr do user data
 */
#define array_setOtherData(arr, des)	if (arr){array_getHeader(arr)->elem_destructor = des}

/**
 * @brief Insert elem to the array. May bring to a realloc call.
 * 
 * @param arr {arr<T>} 
 * @param elem {T} - element to push.
 * @param i {int64_t} - position where the element must be placed.
 */
#define array_insert(arr, elem, ___i)\
	do\
	{\
		if (arr == NULL)\
			array_init(arr, 1);\
		if (arr && array_getHeader(arr)->error_idx == 0 && \
		array_reserve(&arr, array_getHeader(arr)->len + 1) == 0)\
		{\
			for (int ___j = array_getHeader(arr)->len; ___j != ___i; ___j--)\
			{\
				arr[___j] = arr[___j - 1];\
			}\
			arr[___i] = elem;\
			array_getHeader(arr)->len += 1;\
		}\
	}\
	while(0)\

/**
 * @brief Pop out elem from the array.
 * 
 * @param arr {arr<T>} 
 * @param i {int64_t} - position of the element to pop out.
 */
#define array_erase(arr, ___i)\
	do\
	{\
		if (arr == NULL)\
			array_init(arr, 1);\
		if (arr && array_getHeader(arr)->error_idx == 0)\
		{\
			if (___i < 0 || ___i >= INT_MAX)\
				___i = 0;\
			if (___i >= 0 && ___i < array_getHeader(arr)->len)\
			{\
				if (array_getHeader(arr)->elem_destructor)\
					array_getHeader(arr)->elem_destructor(&arr[___i]);\
				for (int ___j = ___i; ___j < array_getHeader(arr)->len - 1; ___j++)\
				{\
					arr[___j] = arr[___j + 1];\
				}\
				array_getHeader(arr)->len -= 1;\
			}\
		}\
	}\
	while(0)\

#define array_swap(arr, i, j)	\
	do\
	{\
		if (arr && array_getHeader(arr)->error_idx == 0 && \
		i >= 0 && i < array_getHeader(arr)->len && \
		j >= 0 && j < array_getHeader(arr)->len)\
		{\
			arr[array_getHeader(arr)->capacity] = arr[i];\
			arr[i] = arr[j];\
			arr[j] = arr[array_getHeader(arr)->capacity];\
		}\
	}\
	while(0)\

#define array_push(arr, elem)	array_insert(arr, elem, array_getHeader(arr)->len)
#define array_append(arr, elem)	array_insert(arr, elem, 0)

#define array_pop(arr)	array_erase(arr, array_getHeader(arr)->len - 1)

#define arrayIter_insert(arr, elem)	array_insert(arr, elem, array_getHeader(arr)->i)

#define arrayIter_erase(arr, elem)	array_erase(arr, array_getHeader(arr)->i)

#endif