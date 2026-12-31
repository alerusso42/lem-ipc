/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:20:43 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/29 21:06:41 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

/**
 * @brief initialize the htable. alloc, delete and hasher function are set with
 * 			the default functions:
 * 
 * ```md
 * alloc: 	key is hard copied, value is soft copied;
 * del:		key is free, val is not;
 * hash:	Murmurhash is used.
 * ```
 * 
 * @param ptr ptr to the htable
 * @param hash_size {size_t} maximum value of the hasher function. 
 * Must be > 0 && < size_t max. n_elements * 1.3 is suggested. 
 * @return int zero if succeed, else one of the following error values:
 * 	```			
 * 		``HTABLE_EINVAL``:	one of the parameter is not valid
 * 		``HTABLE_NOMEM``:	a memory allocation fails (this frees the htable)
 * ```
 */
int 	htable_init(t_htable *ptr, size_t hash_size)
{
	*ptr = (t_htable){0};
	if (hash_size == 0 || hash_size + 1 == 0)
		return (_htable_error(HTABLE_EINVAL, &hash_size));
	ptr->values = ft_calloc(hash_size + 1, sizeof(t_list *));
	if (!ptr->values)
		return (_htable_error(HTABLE_NOMEM, NULL));
	ptr->alloc = _htable_default_alloc;
	ptr->del = _htable_default_del;
	ptr->hasher = _htable_default_hash;
	ptr->hash_size = hash_size;
	return (0);
}

int	_htable_default_alloc(t_htable_pair *pair, char *key, void *val)
{
	pair->key = ft_strdup(key);
	pair->val = val;
	if (!pair->key)
		return (FREE(pair->key), 1);
	return (0);
}
