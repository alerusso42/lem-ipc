/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:20:51 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/25 03:12:42 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

/**
 * @brief deletes each member of the htable. 
 * 
 * @param ptr {t_htable*} ptr to the htable
 */
void 	htable_clear(t_htable *ptr)
{
	for (size_t i = 0; i != ptr->hash_size; i++)
	{
		if (ptr->values[i])
			lst_clear(&ptr->values[i], (void(*)(void*))ptr->del);
	}
}
