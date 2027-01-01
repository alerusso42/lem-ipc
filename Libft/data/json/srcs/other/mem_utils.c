/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 19:03:43 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 19:23:21 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

static void	_jsonItemDestructor(t_htable_pair *pair);

/**
 * @brief frees a t_json and all its children.
 * 
 * @param json {t_json*|NULL} - ptr to json data
 * @return {NULL}
 */
void	*jsonFree(t_json *json)
{
	if (!json)
		return (NULL);
	htable_free(json->_tb);
	free(json->_tb);
	*json = (t_json){0};
	return (NULL);
}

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
	if (htable_init(json->_tb, JSON_START_SIZE) != 0)
		return (false);
	json->_tb->del = _jsonItemDestructor;
	return (true);
}

static void	_jsonItemDestructor(t_htable_pair *pair)
{
	t_jsonItem *item;
	int			type;

	if (!pair)
		return ;
	free(pair->key);
	pair->key = NULL;
	item = pair->val;
	if (!item)
		return (free(pair));
	type = item->_mask & JSON_MASK_TYPES;
	switch (type)
	{
		case (JSON_STRING):
			item->_data.str = str_delete(item->_data.str);
			break ;
	}
	free(item);
	pair->val = NULL;
	free(pair);
}
