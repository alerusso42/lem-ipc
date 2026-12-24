/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   array_private.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 08:50:14 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 10:01:59 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_PRIVATE_H
# define ARRAY_PRIVATE_H
#include "array.h"

# define ARRAY_CAST1	int	(*)(void*, void*)
# define ARRAY_CAST2	int	(*)(void*, void*, void*)
# define ARRAY_LIBFT	0
# if ARRAY_LIBFT == 1
#  define ARR_MEMCMP ft_memcmp
#  define ARR_MEMCPY ft_memcpy
# else
#  define ARR_MEMCMP memcmp
#  define ARR_MEMCPY memcpy
# endif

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