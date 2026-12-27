/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_insert.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 10:02:36 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/27 16:27:39 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

int	_htable_insert(t_htable *ptr, t_htable_find_val *val)
{
	t_list			*node;
	t_htable_val	*pair;

	pair = ft_calloc(1, sizeof(t_htable_val));
	if (!pair)
		return (_htable_error(HTABLE_NOMEM, NULL));
	if (ptr->alloc(pair, val->pair.key, val->pair.val) != 0)
		return (_htable_error(HTABLE_NOMEM, NULL));
	node = lst_new(pair);
	if (!node)
		return (FREE(pair), _htable_error(HTABLE_NOMEM, NULL));
	lst_back(&ptr->values[val->i], node);
	ptr->size++;
	return (0);
}
