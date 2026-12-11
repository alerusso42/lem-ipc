/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 23:20:51 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/11 21:21:37 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

/**
 * @brief deletes each member of the map. 
 * 
 * @param ptr {t_map*} ptr to the map
 */
void 	map_clear(t_map *ptr)
{
	for (size_t i = 0; i != ptr->hash_size; i++)
	{
		if (ptr->values[i])
			lst_clear(&ptr->values[i], (void(*)(void*))ptr->del);
	}
}
