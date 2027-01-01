/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonStringify.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 15:02:45 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 18:35:42 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

static void	_writeChunk(const char *buffer, _t_jsonParser *parser);
static int	_keySort(t_htable_pair **p1, t_htable_pair **p2);

bool	_jsonStringify(t_json *json, _t_jsonParser *parser)
{
	if (json->_mask & JSON_MASK_ERROR_ID)
		return (false);
	_writeChunk("{", parser);
	htable_next_set_cmp(json->_tb, _keySort);
	for (t_htable_pair *pair = htable_next(json->_tb); pair;)
	{
		_writeChunk("\n\t\"", parser);
		_writeChunk(pair->key, parser);
		_writeChunk("\": \"", parser);
		_writeChunk(((t_jsonItem *)pair->val)->_data.str->buff, parser);
		_writeChunk("\"", parser);
		pair = htable_next(json->_tb);
		if (pair)
			_writeChunk(",", parser);
		parser->counter++;
	}
	if (parser->counter != 0)
		_writeChunk("\n}", parser);
	else	
		_writeChunk("}", parser);
	return (true);
}

static void	_writeChunk(const char *buffer, _t_jsonParser *parser)
{
	if (parser->use_str == true)
	{
		str_printf(parser->source.str, "%s", buffer);
	}
	else
	{
		fd_printf(parser->source.fd, "%s", buffer);
	}
}

static int	_keySort(t_htable_pair **p1, t_htable_pair **p2)
{
	return (ft_strncmp((*p1)->key, (*p2)->key, INT_MAX));
}
