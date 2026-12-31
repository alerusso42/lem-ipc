/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_insert.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 10:02:36 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/31 14:24:01 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

static int	_try_expand(t_htable *ptr);

int	_htable_insert(t_htable *ptr, t_htable_find_val *val)
{
	t_list			*node;
	t_htable_pair	*pair;

	pair = ft_calloc(1, sizeof(t_htable_pair));
	if (!pair)
		return (_htable_error(HTABLE_NOMEM, NULL));
	if (ptr->alloc(pair, val->pair.key, val->pair.val) != 0)
		return (_htable_error(HTABLE_NOMEM, NULL));
	node = lst_new(pair);
	if (!node)
		return (FREE(pair), _htable_error(HTABLE_NOMEM, NULL));
	lst_back(&ptr->values[val->i], node);
	ptr->size++;
	if (ptr->it && ptr->it->type == HTABLE_IT_SORT)
		array_free(ptr->it->data.sort_arr);
	if (ptr->expand == false || \
	ptr->size < ptr->hash_size * HTABLE_EXPAND_TRIGGER)
	{
		return (0);
	}
	return (_try_expand(ptr));
}

static int	_try_expand(t_htable *ptr)
{
	size_t	hash_size;

	hash_size = (((double)ptr->hash_size * HTABLE_EXPAND_CHUNK) + 0.5);
	return (htable_rehash(ptr, hash_size));
}
