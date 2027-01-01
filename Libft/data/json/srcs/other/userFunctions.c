/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   userFunctions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 12:13:50 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 19:26:53 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../json_private.h"

static bool	_get_data_path(_t_jsonParser *parser, const char *path);
static bool	_get_data_fd(_t_jsonParser *parser, int fd);
static bool	_get_data_str(_t_jsonParser *parser, t_str *str);
static void	_end_parsing(_t_jsonParser *parser);

#define _jsonInitParser(ptr, type)	_Generic((type), \
		const char*:	_get_data_path, \
		int:			_get_data_fd, \
		t_str *:		_get_data_str)(ptr, type)

//SECTION - jsonParse

bool	_jsonParse_fd(t_json *json, int fd)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, fd) == false)
		return (_jsonSetError(json, &parser, 0), jsonFree(json), false);
	if (_jsonParse(json, &parser) == false)
		return (_end_parsing(&parser), jsonFree(json), false);
	_end_parsing(&parser);
	return (true);
}

bool	_jsonParse_file(t_json *json, const char *path)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, path) == false)
		return (_jsonSetError(json, &parser, 0), jsonFree(json), false);
	if (_jsonParse(json, &parser) == false)
		return (_end_parsing(&parser), jsonFree(json), false);
	_end_parsing(&parser);
	return (true);
}

bool	_jsonParse_str(t_json *json, t_str *str)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, str) == false)
		return (_jsonSetError(json, &parser, 0), jsonFree(json), false);
	if (_jsonParse(json, &parser) == false)
		return (_end_parsing(&parser), jsonFree(json), false);
	_end_parsing(&parser);
	return (true);
}

//SECTION - jsonStringify

bool	_jsonStringify_fd(t_json *json, int fd)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, fd) == false)
		return (_jsonSetError(json, &parser, 0));
	if (_jsonStringify(json, &parser) == false)
		return (_end_parsing(&parser), false);
	_end_parsing(&parser);
	return (true);
}

bool	_jsonStringify_file(t_json *json, const char *path)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, path) == false)
		return (_jsonSetError(json, &parser, 0));
	if (_jsonStringify(json, &parser) == false)
		return (_end_parsing(&parser), false);
	_end_parsing(&parser);
	return (true);
}

bool	_jsonStringify_str(t_json *json, t_str *str)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, str) == false)
		return (_jsonSetError(json, &parser, 0));
	if (_jsonStringify(json, &parser) == false)
		return (_end_parsing(&parser), false);
	_end_parsing(&parser);
	return (true);
}

//SECTION - jsonGetError

bool	_jsonGetError_fd(t_json *json, int fd)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, fd) == false)
		return (_jsonSetError(json, &parser, 0));
	_jsonGetError(json, &parser);
	_end_parsing(&parser);
	return (true);
}

bool	_jsonGetError_file(t_json *json, const char *path)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, path) == false)
		return (_jsonSetError(json, &parser, 0));
	_jsonGetError(json, &parser);
	_end_parsing(&parser);
	return (true);
}

bool	_jsonGetError_str(t_json *json, t_str *str)
{
	_t_jsonParser	parser;

	if (_jsonInitParser(&parser, str) == false)
		return (_jsonSetError(json, &parser, 0));
	_jsonGetError(json, &parser);
	_end_parsing(&parser);
	return (true);
}

//SECTION - utils

static bool	_get_data_path(_t_jsonParser *parser, const char *path)
{
	*parser = (_t_jsonParser){0};
	if (!path)
	{
		parser->err_id = JSON_BUG_VAR;
		return (false);
	}
	parser->source.fd = open(path, O_RDWR);
	if (parser->source.fd < 0)
	{
		parser->err_id = JSON_ERR_VAR_PATH;
		return (false);
	}
	parser->close_fd = true;
	return (true);
}

static bool	_get_data_fd(_t_jsonParser *parser, int fd)
{
	*parser = (_t_jsonParser){0};
	if (fd != -1)
	{
		parser->source.fd = fd;
		return (true);
	}
	parser->err_id = JSON_ERR_VAR_FD;
	return (false);
}

static bool	_get_data_str(_t_jsonParser *parser, t_str *str)
{
	*parser = (_t_jsonParser){0};
	if (str)
	{
		parser->source.str = str;
		return (true);
	}
	parser->err_id = JSON_ERR_VAR_STR;
	return (false);
}

static void	_end_parsing(_t_jsonParser *parser)
{
	if (parser->close_fd == true && parser->source.fd != -1)
		close(parser->source.fd);
	parser->source.fd = -1;
	free(parser->key.buff);
	parser->key.buff = NULL;
	free(parser->val.buff);
	parser->val.buff = NULL;
}

#undef _jsonInitParser