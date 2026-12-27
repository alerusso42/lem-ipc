/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonParse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 12:11:47 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/27 16:30:59 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "json_private.h"

static bool	_getChunk(char *buffer, _t_jsonParser *parser);

bool	___jsonParse(t_json *json, _t_jsonParser *parser)
{
	static char	buffer[JSON_BUFFERSIZE + 1];
	int			i;

	*json = (t_json){0};
	while (_getChunk(buffer, parser) == true)
	{
		if (parser->is_ended == true)
			return (___jsonSetError(json, parser, JSON_ERR_PARSE_OVEREND));
		i = 0;
		if (buffer[0] == '{')
		{
			parser->depth += 1;
			parser->counter += 1;
			i++;
		}
		if (!parser->depth)
		{
			if (!parser->counter)
				return (___jsonSetError(json, parser, JSON_ERR_PARSE_START));
			else
				return (___jsonSetError(json, parser, JSON_ERR_PARSE_BLOCK));
		}
		while (buffer[i] && ft_isspace(buffer[i]) == true)
		{
			if (buffer[i] == '\n')
				parser->line++;
			i++;
			parser->counter++;
		}
		if (buffer[i] == '}')
		{
			parser->depth -= 1;
			if (parser->depth == 0)
				parser->is_ended = true;
		}
	}
	if (parser->is_ended == false)
		return (___jsonSetError(json, parser, JSON_ERR_PARSE_END));
	return (true);
}

static bool	_getChunk(char *buffer, _t_jsonParser *parser)
{
	int64_t	bytes;
	char	*input;

	if (parser->use_str == true)
	{
		input = parser->source.str->buff + parser->counter;
		bytes = ft_strlcpy(buffer, input, JSON_BUFFERSIZE);
	}
	else
	{
		bytes = read(parser->source.fd, buffer, JSON_BUFFERSIZE);
		buffer[(bytes < 0) ? 0 : bytes] = '\0';
	}
	if (bytes <= 0)
		return (false);
	parser->counter += (int64_t)bytes;
	return (true);
}
