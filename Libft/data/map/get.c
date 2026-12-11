/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:20:46 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/11 21:17:44 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

/**
 * @brief Returns the ptr to the value associated with the key, or a NULL ptr.
 * 
 * @param ptr {t_map *}	ptr to the map
 * @param key {char *}	a null terminated string with the key associated to the
 * 						value to search.
 * @return The ptr with the value, or NULL if not found.
 */
void 	*map_get(t_map *ptr, char *key)
{
	t_map_find_val	val;

	if (!ptr || !key)
		return (_map_error(MAP_EINVAL, NULL), NULL);
	if (_map_find(ptr, key, NULL, &val) == false)
		return (_map_error(MAP_NOTFOUND, key), NULL);
	return (val.pair.val);
}
