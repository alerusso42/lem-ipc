/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   number.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/02 13:28:04 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/02 16:04:06 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

static bool	_setNumber(t_json *json, _t_jsonParser *parser);

bool	_parseNumber(t_json *json, _t_jsonParser *parser)
{
	char	c;

	(void)json;
	if (parser->state != JSON_PARSE_VALUE)
		return (false);
	parser->state = JSON_PARSE_COMMA;
	parser->type_curr = JSON_INT;
	str_clear(&parser->val);
	str_addr(&parser->val, parser->buff[parser->i]);
	while (_getChar(parser, &c) == true && ft_strchr("0123456789", c))
		str_addr(&parser->val, c);
	while (ft_isspace(c) && _getChar(parser, &c));
	if (c != ',' && c != '}')
		return (false);
	parser->stop_read = true;
	return (_setNumber(json, parser));
}

static bool	_setNumber(t_json *json, _t_jsonParser *parser)
{
	int	n;

	if (str_satoi(&parser->val, &n) != 0)
		return (_jsonSetError(json, parser, JSON_ERR_PARSE_INT_OVERFLOW));
	if (_setVal(json, parser, &n) == false)
		return (false);
	str_clear(&parser->key);
	str_clear(&parser->val);
	parser->type_curr = 0;
	return (true);	
}
