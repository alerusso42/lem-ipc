/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonParse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 12:11:47 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/02 16:09:28 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

bool	_jsonParse(t_json *json, _t_jsonParser *parser)
{
	static char	stack_buffer[JSON_BUFFERSIZE + 1];

	if (_jsonInitObject(json) == false)
		return (_jsonSetError(json, parser, JSON_ERR_OTHER_NOMEM));
	parser->buff = stack_buffer;
	while (1)
	{
		if (!parser->buff || !parser->buff[parser->i])
		{
			if (_getChunk(parser) == false)
				break ;
		}
		if (parser->buff[parser->i] && parser->is_ended == true)
			return (_jsonSetError(json, parser, JSON_ERR_PARSE_OVEREND));
		while (parser->buff[parser->i] && ft_isspace(parser->buff[parser->i]) == true)
		{
			if (parser->buff[parser->i] == '\n')
				parser->line++;
			parser->i++;
			parser->counter++;
		}
		switch (parser->buff[parser->i])
		{
			case '{':
				parser->depth += 1;
				parser->state = JSON_PARSE_KEY;
				break ;
			case '}':
				if (parser->state != JSON_PARSE_COMMA && parser->state != JSON_PARSE_KEY)
					return (_jsonSetError(json, parser, JSON_ERR_PARSE_END));
				parser->depth -= 1;
				break ;
			case ',':
				if (parser->state != JSON_PARSE_COMMA)
					return (_jsonSetError(json, parser, JSON_ERR_PARSE_COMMA));
				parser->state = JSON_PARSE_KEY;
				break ;
			case ':':
				if (parser->state != JSON_PARSE_DOTS)
					return (_jsonSetError(json, parser, JSON_ERR_PARSE_DOTS));
				parser->state = JSON_PARSE_VALUE;
				break ;
			case '"':
				if (_parseStr(json, parser) == false)
					return (_jsonSetError(json, parser, 0));
				break ;
			case '0':case '1':case '2':case '3':case '4':case '-':
			case '5':case '6':case '7':case '8':case '9':case '+':
				if (_parseNumber(json, parser) == false)
					return (_jsonSetError(json, parser, 0));
				break ;
			default:
				return (_jsonSetError(json, parser, JSON_ERR_PARSE_UNKNOWN));
		}
		if (parser->depth <= 0)
		{
			if (parser->counter == 0)
				return (_jsonSetError(json, parser, JSON_ERR_PARSE_START));
			else if (parser->depth < 0)
				return (_jsonSetError(json, parser, JSON_ERR_PARSE_END));
			else
			{
				parser->state = JSON_PARSE_END;
				parser->is_ended = true;
			}
		}
		if (parser->stop_read == false)
		{
			parser->counter += 1;
			parser->i++;
		}
		else
			parser->stop_read = false;
	}
	if (parser->is_ended == false)
		return (_jsonSetError(json, parser, JSON_ERR_PARSE_END));
	return (true);
}

bool	_setVal(t_json *json, _t_jsonParser *parser, void *val)
{
	int			err_id;
	t_jsonItem	*item;

	item = malloc(sizeof(t_jsonItem));
	if (!item)
		return (free(val), _jsonSetError(json, parser, JSON_ERR_OTHER_NOMEM));
	switch (parser->type_curr)
	{
		case (JSON_STRING):
			item->_data.str = val;
			break ;
		case (JSON_INT):
			item->_data.n_int = *(int *)val;
			break ;
		default :
			err_printf("add the typessssssssssssssssssssss");
			exit(1);//develop only
	}
	item->_mask = parser->type_curr;
	item->_mask |= json->_mask;
	err_id = htable_add(json->_tb, parser->key.buff, item);
	if (err_id == 0)
		return (true);
	free(val);
	free(item);
	if (err_id == HTABLE_EXIST)
		return (_jsonSetError(json, parser, JSON_ERR_PARSE_OVERKEY));
	else
		return (_jsonSetError(json, parser, JSON_BUG_VAR));	
}
