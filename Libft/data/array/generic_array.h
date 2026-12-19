/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generic_array.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 19:34:47 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/19 16:10:58 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_H
# define ARRAY_H

# include "../../libft.h"
# include "assert.h"

typedef struct s_arr_data
{
	int64_t	len;
	int64_t	capacity;
	int64_t	i;
	int8_t	error:1;
}		t_arr_data;

#define _arr_header(ptr)	(t_arr_data *)(((void *)ptr) - sizeof(t_arr_data))

//SECTION - implementation

#define array_init(ptr, nmemb)\
{\
	do\
	{\
		t_arr_data	*header;\
		int64_t		size;\
\
		size = nmemb * sizeof(ptr);\
		assert(ptr == NULL, (size < 0));\
		assert(nmemb != 0 || size / nmemb != sizeof(ptr));\
		header = malloc((nmemb * sizeof(ptr)) + sizeof(t_arr_data));\
		assert(ptr != NULL);\
		header->len = 0;\
		header->capacity = nmemb;\
		header->i = 0;\
		header->error = 1;\
		ptr = (void *)(header + 1);\
	}\
	while (0)\
}

#define array_push(ptr, elem)\
{\
	do\
	{\
		if (ptr == NULL)\
			array_init(ptr, 1);\
		if (_arr_header(ptr)->error == 1)\
			;\
		else if (_arr_header(ptr)->len >= _arr_header(ptr)->capacity)\
		{\
			if (_arr_header(ptr)->capacity < 2)\
				_arr_header(ptr)->capacity = 2;\
			else\
			{\
				_arr_header(ptr)->capacity *= 1.5;\
				_arr_header(ptr)->capacity += 1.5;\
			}\
			if (_arr_header(ptr)->capacity < 0)\
				_arr_header(ptr)->error = 1;\
			else\
			{\
				_arr_header(ptr) = realloc(nmemb * sizeof(ptr)) + sizeof(t_arr_data);\
				assert(_arr_header(ptr) != NULL);\
			}\
		}\
		if (_arr_header(ptr)->error == 0)\
		{\
			ptr[arr_header(ptr)->len] = elem;\
			_arr_header(ptr)->len += 1;\
		}\
	}\
	while (0)\
}

#define array_pop(ptr)\
{\
	do\
	{\
		if (ptr == NULL)\
			array_init(ptr, 1);\
		if (_arr_header(ptr)->error == 1)\
			;\
		else if (_arr_header(ptr)->len >= _arr_header(ptr)->capacity)\
		{\
			if (_arr_header(ptr)->capacity < 2)\
				_arr_header(ptr)->capacity = 2;\
			else\
			{\
				_arr_header(ptr)->capacity *= 1.5;\
				_arr_header(ptr)->capacity += 1.5;\
			}\
			if (_arr_header(ptr)->capacity < 0)\
				_arr_header(ptr)->error = 1;\
			else\
			{\
				_arr_header(ptr) = realloc(nmemb * sizeof(ptr)) + sizeof(t_arr_data);\
				assert(_arr_header(ptr) != NULL);\
			}\
		}\
		if (_arr_header(ptr)->error == 0)\
		{\
			ptr[arr_header(ptr)->len] = elem;\
			_arr_header(ptr)->len += 1;\
		}\
	}\
	while (0)\
}

#endif