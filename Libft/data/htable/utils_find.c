/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_find.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:37:21 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/29 19:50:22 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

// returns true if found
// else false
bool	_htable_find(t_htable *ptr, const char *key, void *new_val, t_htable_find_val *val)
{
	val->i = ptr->hasher(key) % ptr->hash_size;
	val->pair.key = (char *)(void *)key;
	val->pair.val = new_val;
	if (!ptr->values[val->i])
		return (false);
	val->head = ptr->values[val->i];
	val->node = val->head;
	while (val->node)
	{
		if (ft_strncmp(key, ((t_htable_pair *)val->node->content)->key, INT_MAX) == 0)
			break ;
		val->node = val->node->next;
	}
	if (!val->node)
		return (false);
	val->pair.val = ((t_htable_pair *)val->node->content)->val;
	return (true);
}

/**
 * @brief check if a key exists or not in the htable.
 * 
 * @param ptr {t_htable*}	ptr to the htable
 * @param key {char*}	the key to check
 * @return true if the key exists, 
 * @return false otherwise.
 */
bool	htable_find(t_htable *ptr, const char *key)
{
	t_htable_find_val	val;

	val = (t_htable_find_val){0};
	return (_htable_find(ptr, key, NULL, &val));
}
