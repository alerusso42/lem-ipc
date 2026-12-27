/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delete.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:24:15 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/27 16:27:08 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

void 	_htable_del(t_htable *ptr, t_htable_find_val *val)
{
	if (val->node == val->head)
		ptr->values[val->i] = ptr->values[val->i]->next;
	lst_delone(&val->node, (void(*)(void*))ptr->del);
	ptr->size--;
}

/**
 * @brief deletes a key-value pair
 * 
 * @param ptr {t_htable*} ptr to the htable
 * @param key {char *}	a null terminated string with the key associated 
 * 							to the value to delete.
 */
void 	htable_del(t_htable *ptr, char *key)
{
	t_htable_find_val	val;

	if (!ptr || !key)
		return (_htable_error(HTABLE_EINVAL, NULL), (void)0);
	if (_htable_find(ptr, key, NULL, &val) == false)
		return (_htable_error(HTABLE_NOTFOUND, key), (void)0);
	return (_htable_del(ptr, &val));
}
