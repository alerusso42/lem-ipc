/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:19:03 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/31 14:19:29 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

/**
 * @brief free all memory and data associated with the htable.
 * 
 * @param ptr {t_htable*} ptr to the htable
 */
void 	htable_free(t_htable *ptr)
{
	if (!ptr)
		return ;
	htable_clear(ptr);
	FREE(ptr->values);
	if (ptr->it && ptr->it->type == HTABLE_IT_SORT)
		array_free(ptr->it->data.sort_arr);
	FREE(ptr->it);
	*ptr = (t_htable){0};
}

void	_htable_default_del(t_htable_pair *pair)
{
	FREE(pair->key);
	FREE(pair);
}
