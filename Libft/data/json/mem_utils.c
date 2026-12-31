/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 19:03:43 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/29 21:45:37 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "json_private.h"

bool	_jsonInitObject(t_json *json)
{
	t_htable	*tb;

	if (!json)
		return (false);
	tb = malloc(sizeof(t_htable));
	if (!tb)
		return (false);
	*json = (t_json){0};
	json->_tb = tb;
	return (htable_init(json->_tb, JSON_START_SIZE) == 0);
}
