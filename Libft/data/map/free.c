/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 01:19:03 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/11 21:18:23 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map_internal.h"

/**
 * @brief free all memory and data associated with the map.
 * 
 * @param ptr {t_map*} ptr to the map
 */
void 	map_free(t_map *ptr)
{
	map_clear(ptr);
	FREE(ptr->values);
	*ptr = (t_map){0};
}

void	_map_default_del(t_map_val *pair)
{
	FREE(pair->key);
	FREE(pair);
}
