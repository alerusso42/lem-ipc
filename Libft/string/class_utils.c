/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   class_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 09:46:42 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/18 13:49:35 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "string.h"
#include "string_private.h"

//SECTION - private

//ANCHOR - _str_reset
/*

//	!!!This function is private! It shouldn't be used!

//	Resets the string object's buffer to the given size.

	@input:		[t_str *this]----->	pointer to string object
				[int i]----------->	new buffer size
	@return:	[t_str *]--------->	pointer to string object
	@variables:	none
*/
t_str	*_str_reset(t_str *this, int i)
{
	FREE(this->buff);
	this->buff = NULL;
	_str_set(this);
	if (i < 0)
	{
		this->capacity = 0;
		this->len = 0;
		return (this);
	}
	this->capacity = i;
	this->len = i;
	this->buff = CALLOC(i + 1, sizeof(char));
	if (!this->buff)
		return (_str_set_error(this, E_ALLOC, "dup"));
	return (this);
}

void	_str_set(t_str *this)
{
	this->err = 0;
	this->i = 0;
}

void	str_clear(t_str *this)
{
	if (!this)
		return ;
	if (this->len > 0)
		this->buff[0] = '\0';
	this->len = 0;
	this->i = 0;
	this->err = 0;
}

t_str_iterator	str_get_iterator(t_str *this)
{
	t_str_iterator	it;

	it = (t_str_iterator){0};
	it.begin = this->buff;
	it.half = this->buff + this->len / 2;
	it.end = this->buff + this->len;
	it.i = it.begin;
	return (it);
}
