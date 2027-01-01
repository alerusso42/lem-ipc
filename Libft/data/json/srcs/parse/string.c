/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 19:29:16 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 19:36:00 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

bool	_parseStr(t_json *json, _t_jsonParser *parser)
{
	char	c;
	t_str	*str;

	if (parser->state == JSON_PARSE_KEY)
	{
		parser->state = JSON_PARSE_DOTS;
		str = &parser->key;
	}
	else if (parser->state == JSON_PARSE_VALUE)
	{
		parser->state = JSON_PARSE_COMMA;
		parser->type_curr = JSON_STRING;
		str = &parser->val;
	}
	else
		return (false);
	str_clear(str);
	while (_getChar(parser, &c) == true && c != '"')
		str_addr(str, c);
	if (c != '"')
		return (false);
	if (str->len == 0)
		str_addr(str, '\0');
	return (_setStr(json, parser));
}

bool	_setStr(t_json *json, _t_jsonParser *parser)
{
	t_str	*copy;

	if (parser->type_curr != JSON_STRING)
		return (true);
	copy = str_deep_copy(&parser->val);
	if (!copy)
		return (_jsonSetError(json, parser, JSON_ERR_OTHER_NOMEM));
	if (_setVal(json, parser, copy) == false)
		return (false);
	str_clear(&parser->key);
	str_clear(&parser->val);
	parser->type_curr = 0;
	return (true);	
}
