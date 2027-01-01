/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonParse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 12:11:47 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 18:35:34 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

static bool	_getChunk(_t_jsonParser *parser);
static bool	_getChar(_t_jsonParser *parser, char *c);
static bool	_parseStr(t_json *json, _t_jsonParser *parser);
static bool	_setStr(t_json *json, _t_jsonParser *parser);
static bool	_setVal(t_json *json, _t_jsonParser *parser, void *v);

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
		parser->counter += 1;
		parser->i++;
	}
	if (parser->is_ended == false)
		return (_jsonSetError(json, parser, JSON_ERR_PARSE_END));
	return (true);
}

static bool	_getChunk(_t_jsonParser *parser)
{
	int64_t	bytes;

	if (parser->use_str == true)
	{
		if (parser->state != JSON_PARSE_START)
			return (false);
		parser->buff = parser->source.str->buff;
		return (true);
	}
	bytes = read(parser->source.fd, parser->buff, JSON_BUFFERSIZE);
	parser->buff[(bytes < 0) ? 0 : bytes] = '\0';
	if (bytes <= 0)
		return (false);
	return (true);
}

static bool	_getChar(_t_jsonParser *parser, char *c)
{
	if (parser->buff[parser->i] == '\0' && _getChunk(parser) == false)
		return (false);
	*c = parser->buff[++parser->i];
	parser->counter++;
	return (true);
}

static bool	_parseStr(t_json *json, _t_jsonParser *parser)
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

static bool	_setStr(t_json *json, _t_jsonParser *parser)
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

static bool	_setVal(t_json *json, _t_jsonParser *parser, void *val)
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
