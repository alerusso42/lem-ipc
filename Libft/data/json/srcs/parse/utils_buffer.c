/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_buffer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 19:31:19 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 19:32:37 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

bool	_getChunk(_t_jsonParser *parser)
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

bool	_getChar(_t_jsonParser *parser, char *c)
{
	if (parser->buff[parser->i] == '\0' && _getChunk(parser) == false)
		return (false);
	*c = parser->buff[++parser->i];
	parser->counter++;
	return (true);
}
