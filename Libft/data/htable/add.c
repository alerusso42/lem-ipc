/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 00:50:00 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/29 21:05:25 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

/**
 * @brief add an element to the htable.
 * 			Note that adding an element that already exists results in a 
 * 			HTABLE_ERROR error; use htable_replace instead.
 * 			htable_add should be used when you want to be sure not to replace
 * 			old member.
 * 
 * @param ptr {t_htable*}		ptr to the htable
 * @param key {char*}		the key associated with the value to add.
 * @param new_val {void*}	the data associated with the key.
 * @return int zero if succeed, else one of the following error values:
 * 	```
 * 		``HTABLE_EINVAL``:	one of the parameter is not valid
 * 		``HTABLE_EXIST``:	an element with the same key already exist
 * ```
 */
int 	htable_add(t_htable *ptr, const char *key, void *new_val)
{
	t_htable_find_val	val;

	if (!ptr || !key || !new_val)
		return (_htable_error(HTABLE_EINVAL, NULL));
	if (_htable_find(ptr, key, new_val, &val) == true)
		return (_htable_error(HTABLE_EXIST, NULL));
	return (_htable_insert(ptr, &val));
}
