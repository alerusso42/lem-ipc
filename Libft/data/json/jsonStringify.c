/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonStringify.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 15:02:45 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/27 16:31:27 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "json_private.h"

static void	_writeChunk(const char *buffer, _t_jsonParser *parser);

bool	___jsonStringify(t_json *json, _t_jsonParser *parser)
{
	if (json->_mask & JSON_MASK_ERROR_ID)
		return (false);
	_writeChunk("{}", parser);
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
