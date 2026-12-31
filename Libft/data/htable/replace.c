/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   replace.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:22:21 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/29 21:06:25 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

/**
 * @brief add/replace an element to the htable.
 * 
 * @param ptr {t_htable*}		ptr to the htable
 * @param key {char*}		the key associated with the value to add.
 * @param new_val {void*}	the data associated with the key.
 * @return int zero if succeed, else one of the following error values:
 * ```			
 * 		``HTABLE_EINVAL``:	one of the parameter is not valid
 * ```
 */
int htable_replace(t_htable *ptr, const char *key, void *new_val)
{
	t_htable_find_val	val;

	if (!ptr || !key || !new_val)
		return (_htable_error(HTABLE_EINVAL, NULL));
	if (_htable_find(ptr, key, new_val, &val) == true)
		_htable_del(ptr, &val);
	return (_htable_insert(ptr, &val));
}
