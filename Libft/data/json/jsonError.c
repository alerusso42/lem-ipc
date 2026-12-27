/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   jsonError.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 12:55:55 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/27 16:30:26 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "json_private.h"

bool	___jsonSetError(t_json *json, _t_jsonParser *parser, int error_id)
{
	json->_mask &= ~((int64_t)-1 & (((int64_t)1 << JSON_MASK_OFFSET_LINE) - 1));
	json->_mask |= (parser->line << JSON_MASK_OFFSET_LINE);
	if (error_id == 0)
		error_id = parser->err_id;
	error_id &= JSON_ERRMAX - 1;
	json->_mask &= ~(JSON_MASK_ERROR_ID);
	json->_mask |= (error_id << JSON_MASK_OFFSET_ERR);
	if (parser->close_fd == true)
		close(parser->source.fd);
	parser->source.fd = -1;
	return (false);
}

bool	___jsonGetError(t_json *json, _t_jsonParser *parser)
{
	int32_t	line;
	int32_t	id;

	id = json->_mask & JSON_MASK_ERROR_ID;
	line = json->_mask >> JSON_MASK_OFFSET_LINE;
	(void)parser;
	ft_printf("jsonError: id %d, line %d\n", id, line);
	return (true);
}
