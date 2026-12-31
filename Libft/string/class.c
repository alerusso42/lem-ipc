/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   class.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 20:55:45 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/29 21:30:16 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "string.h"
#include "string_private.h"

static t_str	_str_constructor(t_str *str, const char *buff, int64_t size);
static int		_str_new(t_str **str, const char *buff, int64_t size);

/**
 * @brief initialize a string, using the stack.
 * 
 * @param str {t_str*} address of a t_str object
 * @param buff {const char* | NULL} buffer to copy
 * @return t_str str.err is set to indicate errors, using e_str_error enum
 */
t_str	_str_constructor_buffer(t_str *str, const char *buff)
{
	return (_str_constructor(str, buff, 0));
}

/**
 * @brief initialize a string, using the stack.
 * 
 * @param str {t_str*} address of a t_str object
 * @param size {int64_t} initial capacity. MUST be >= 0 && < INT64_MAX
 * @return t_str str.err is set to indicate errors, using e_str_error enum
 */
t_str	_str_constructor_size(t_str *str, int64_t size)
{
	return (_str_constructor(str, NULL, size));
}

/**
 * @brief initialize a string, using the heap.
 * 
 * @param str {t_str**} address of a t_str ptr
 * @param buff {const char* | NULL} buffer to copy
 * @return int zero if succeed, else a non-zero integer from e_str_error enum
 */
int	_str_new_buffer(t_str **str, const char *buff)
{
	return (_str_new(str, buff, 0));
}

/**
 * @brief initialize a string, using the heap.
 * 
 * @param str {t_str**} address of a t_str ptr
 * @param size {int64_t} initial capacity. MUST be >= 0 && < INT64_MAX
 * @return int zero if succeed, else a non-zero integer from e_str_error enum
 */
int	_str_new_size(t_str **str, int64_t size)
{
	return (_str_new(str, NULL, size));
}

//Initialize a stack string object.
static t_str	_str_constructor(t_str *str, const char *buff, int64_t size)
{
	STR_LOG("%s\tconstructor\n", buff);
	*str = (t_str){0};
	str->capacity = -1;
	if (buff != NULL)
	{
		if (str_sdup(str, buff)->err != 0)
			return (*str);
	}
	else
	{
		if (size < 0 || size + 1 < 0)
			return (*_str_set_error(str, E_PARAM, "_str_constructor"));
		str->buff = malloc(size + 1);
		if (str->buff == NULL)
			return (*_str_set_error(str, E_ALLOC, "_str_constructor"));
		str->capacity = size + 1;
	}
	_str_set(str);
	return (*str);
}

//	Initialize a heap string object.
static int	_str_new(t_str **str, const char *buff, int64_t size)
{
	*str = CALLOC(1, sizeof(t_str));
	if (!*str)
		return (EXIT_FAILURE);
	_str_constructor(*str, buff, size);
	_str_garbage_collector(*str, false);
	return (EXIT_SUCCESS);
}

//ANCHOR - _str_destructor
/*
	!!!This function is private! It shouldn't be used!

	Destructor for both stack and heap string objects.

	@input:		[void *str]----->	pointer to string object
	@return:	none
	@variables:	none
	
//REVIEW
//	If the string is heap allocated,
	it calls the garbage collector to remove it from the list
	and frees the string object itself.
*/
void	_str_destructor(void *str)
{
	STR_LOG("%s\tdestructor\n", ((t_str *)str)->buff);
	FREE(((t_str *)str)->buff);
	if (((t_str *)str)->_garbage_coll_node)
	{
		_str_garbage_collector(((t_str *)str), true);
		FREE(str);
	}
}

//ANCHOR - str_new
/*
//	Destroys all heap string objects.
	Always safe to call.

	@input:		none
	@return:	none
	@variables:	none
	@usage:	*-------------------------------*	
			|	str_terminate();			|
			*-------------------------------*
*/
void	str_terminate(void)
{
	_str_garbage_collector(NULL, true);
}

t_str	*str_delete(t_str *this)
{
	if (!this)
		return (NULL);
	_str_reset(this, -1);
	free(this);
	return (NULL);
}

t_str	*str_print(t_str *this)
{
	return (ft_printf("%s\n", this->buff), this);
}

/**
 * @brief returns a deep copy of a initialized ``t_str``.
 * 
 * @param str {t_str*} - an initialized instance of ``t_str``.
 * @return {t_str* | NULL} - the copy if succeed, else NULL. 
 */
t_str	*str_deep_copy(t_str *str)
{
	t_str	*copy;

	if (!str)
		return (NULL);
	copy = MALLOC(sizeof(t_str));
	if (!copy)
		return (NULL);
	*copy = *str;
	if (!str->buff)
		return (copy);
	copy->buff = ft_deep_copy(str->buff, str->capacity, sizeof(char));
	if (!copy->buff)
		FREE(copy);
	return (copy);
}
