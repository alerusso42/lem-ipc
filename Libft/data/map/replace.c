/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   replace.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:22:21 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/11 21:28:30 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

/**
 * @brief add/replace an element to the map.
 * 
 * @param ptr {t_map*}		ptr to the map
 * @param key {char*}		the key associated with the value to add.
 * @param new_val {void*}	the data associated with the key.
 * @return int zero if succeed, else a value stated in the MAP_ERROR enum.
 */
int map_replace(t_map *ptr, char *key, void *new_val)
{
	t_map_find_val	val;

	if (!ptr || !key || !new_val)
		return (_map_error(MAP_EINVAL, NULL));
	if (_map_find(ptr, key, new_val, &val) == true)
		_map_del(ptr, &val);
	return (_map_insert(ptr, &val));
}
