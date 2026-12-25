/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:19:03 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/25 03:12:46 by alerusso42       ###   ########.fr       */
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
	htable_clear(ptr);
	FREE(ptr->values);
	*ptr = (t_htable){0};
}

void	_htable_default_del(t_htable_val *pair)
{
	FREE(pair->key);
	FREE(pair);
}
