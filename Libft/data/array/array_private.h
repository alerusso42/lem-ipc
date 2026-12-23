/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_private.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 08:50:14 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/23 14:41:23 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_PRIVATE_H
# define ARRAY_PRIVATE_H
#include "array.h"

enum e_arrayError
{
	E_ARR_NONE,
	E_ARR_PARAM,
	E_ARR_NPOS,
	E_ARR_HANDLE,
	E_ARR_FATAL,
	E_NUM
};

#define ARRAY_ERRORS \
(const char[E_ARR_NUM])\
{\
	[E_ARR_PARAM] = "Array: invalid parameter",\
	[E_ARR_NPOS] = "Array: element not found",\
}

#endif