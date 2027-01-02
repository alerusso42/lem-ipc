/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonError.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 12:55:55 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/02 15:49:33 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

static int	_getError(_t_jsonParser *parser);

bool	_jsonSetError(t_json *json, _t_jsonParser *parser, int error_id)
{
	json->_mask &= ((int64_t)-1 & (((int64_t)1 << JSON_MASK_OFFSET_LINE) - 1));
	json->_mask |= (parser->line << JSON_MASK_OFFSET_LINE);
	if (error_id == 0)
		error_id = _getError(parser);
	error_id &= JSON_ERRMAX - 1;
	json->_mask &= ~JSON_MASK_ERROR_ID;
	json->_mask |= (error_id << JSON_MASK_OFFSET_ERR);
	if (parser->close_fd == true)
		close(parser->source.fd);
	parser->source.fd = -1;
	_jsonGetError(json, parser);
	return (false);
}

bool	_jsonGetError(t_json *json, _t_jsonParser *parser)
{
	int32_t	line;
	int32_t	id;

	id = (json->_mask & JSON_MASK_ERROR_ID) >> JSON_MASK_OFFSET_ERR;
	line = json->_mask >> JSON_MASK_OFFSET_LINE;
	(void)parser;
	err_printf("jsonError: id %d, line %d\n", id, line);
	return (true);
}

static int	_getError(_t_jsonParser *parser)
{
	if (parser->err_id)
		return (parser->err_id);
	switch (parser->state)
	{
		case (JSON_PARSE_START):
			return (JSON_ERR_PARSE_START);
		case (JSON_PARSE_END):
			return (JSON_ERR_PARSE_END);
		case (JSON_PARSE_OBJECT):
			return (JSON_ERR_PARSE_KEY);
		case (JSON_PARSE_DOTS):
			return (JSON_ERR_PARSE_DOTS);
		case (JSON_PARSE_VALUE):
			return (JSON_ERR_PARSE_EMPTY);
		default :
			return (JSON_ERR_PARSE_UNKNOWN);	
	}
}
