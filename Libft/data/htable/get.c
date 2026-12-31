/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:20:46 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/29 19:16:58 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

/**
 * @brief Returns the ptr to the value associated with the key, or a NULL ptr.
 * 
 * @param ptr {t_htable *}	ptr to the htable
 * @param key {char *}	a null terminated string with the key associated to the
 * 						value to search.
 * @return The ptr with the value, or NULL if not found.
 */
void 	*htable_get(t_htable *ptr, const char *key)
{
	t_htable_find_val	val;

	if (!ptr || !key)
		return (_htable_error(HTABLE_EINVAL, NULL), NULL);
	if (_htable_find(ptr, key, NULL, &val) == false)
		return (_htable_error(HTABLE_NOTFOUND, (void *)key), NULL);
	return (val.pair.val);
}
