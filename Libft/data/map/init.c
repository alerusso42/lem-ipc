/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:20:43 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/11 21:36:06 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

/**
 * @brief initialize the map. alloc, delete and hasher function are set with
 * 			the default functions:
 * 
 * ```md
 * alloc: 	key is hard copied, value is soft copied;
 * del:		key is free, val is not;
 * hash:	Murmurhash is used.
 * ```
 * 
 * @param ptr ptr to the map
 * @param hash_size {size_t} maximum value of the hasher function. 
 * Must be > 0 && < size_t max. n_elements * 1.3 is suggested. 
 * @return zero if succeed, else a value stated in the MAP_ERROR enum.
 */
int 	map_init(t_map *ptr, size_t hash_size)
{
	*ptr = (t_map){0};
	if (hash_size == 0 || hash_size + 1 == 0)
		return (_map_error(MAP_INIT_EINVAL, &hash_size));
	ptr->values = ft_calloc(hash_size + 1, sizeof(t_list));
	if (!ptr->values)
		return (_map_error(MAP_NOMEM, NULL));
	ptr->alloc = _map_default_alloc;
	ptr->del = _map_default_del;
	ptr->hasher = _map_default_hash;
	ptr->hash_size = hash_size;
	return (0);
}

int	_map_default_alloc(t_map_val *pair, char *key, void *val)
{
	pair->key = ft_strdup(key);
	pair->val = val;
	if (!pair->key)
		return (FREE(pair->key), 1);
	return (0);
}
