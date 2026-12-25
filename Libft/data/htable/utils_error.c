/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:43:06 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/25 04:27:33 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

int	__htable_error(t_htable *ptr, int code, void *data, const char *caller)
{
	HTABLE_LOG("Map Error:");
	if (code > HTABLE_SECTION_CRITICAL)
	{
		HTABLE_LOG("\033[31m Critical Error\033[0m");
		ptr->fail = true;
		htable_clear(ptr);
	}
	HTABLE_LOG(" in function *%s*\n", caller);
	switch (code)
	{
	case HTABLE_OK:
		HTABLE_SWITCH_LOG("No errors found");
	case HTABLE_EXIST:
		HTABLE_SWITCH_LOG("Key %s already exist", data);
	case HTABLE_NOTFOUND :
		HTABLE_SWITCH_LOG("Key %s not found", data);
	case HTABLE_BUG:
		HTABLE_SWITCH_LOG("Bug: %s", data);
	case HTABLE_EINVAL:
	case HTABLE_INIT_EINVAL:
		HTABLE_SWITCH_LOG("Bad parameter");
	case HTABLE_NOMEM:
		HTABLE_SWITCH_LOG("Allocation failure");
	}
	HTABLE_LOG("\n");
	return (code);
}
