/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json_private.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 20:21:50 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/02 15:59:13 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JSON_PRIVATE
# define JSON_PRIVATE
# include "json.h"
# define JSON_BUFFERSIZE (1 << 9)
# define JSON_START_SIZE 16
# if JSON_BUFFERSIZE <= 0 || JSON_BUFFERSIZE > (1 << 16)
#  error Json: Invalid buffersize
# endif

# define JSON_MASK_OFFSET_ERR 27ULL
# define JSON_MASK_ERROR_ID	(uint64_t)((1ULL << JSON_MASK_OFFSET_ERR) | \
							(1ULL << (JSON_MASK_OFFSET_ERR + 1)) | \
							(1ULL << (JSON_MASK_OFFSET_ERR + 2)) | \
							(1ULL << (JSON_MASK_OFFSET_ERR + 3)) | \
							(1ULL << (JSON_MASK_OFFSET_ERR + 4)))

/*
	Bit explaination for mask (Default value is zero for each bit).
```md
___________________________________________________________________________
	|name       | bits   | description                                         |
	|--------------------------------------------------------------------------|
	|type       | {0-7}  | the item data type                                  |
	|array_type | {8-14} | the array elements data type (if type != array, 0)  |
	|ownership  | {15}   | if 0, jsonFree free data; else the user must do it. |
	|own_set    | {16}   | if bit OWN has been set or not.                     |
	|array_mode | {17}   | if 0, array fields are jsonItem; else are raw data  |
	|unused bits| {18-26}| unused                                              |
	|error_id   | {27-31}| last error id                                       |
	|error_line | {32-63}| the line/node id where last error occured           |
	|--------------------------------------------------------------------------|
```
*/
enum e_jsonPrivate
{
	JSON_MASK_OFFSET_OPT =	(JSON_NUM_TYPES * 2) + 1,
	JSON_MASK_OFFSET_LINE =	32,
	JSON_ERRMAX =			1 << (JSON_MASK_OFFSET_LINE - JSON_MASK_OFFSET_ERR),
	JSON_MASK_TYPES = 		(1 << JSON_NUM_TYPES) - 1,
	JSON_MASK_TYPES_ARR =	((JSON_MASK_TYPES + 1) << JSON_NUM_TYPES) - 1,
	JSON_MASK_OWN =			(1 << (JSON_MASK_OFFSET_OPT)),//1 if owned by user
	JSON_MASK_OWN_SET =		(1 << (JSON_MASK_OFFSET_OPT + 1)),//if OWN is set
	JSON_MASK_ARRAY_MODE =	(1 << (JSON_MASK_OFFSET_OPT + 2)),//array mode
	JSON_ERR_OK =			0,
	JSON_ERR_VAR_FD,
	JSON_ERR_VAR_PATH,
	JSON_ERR_VAR_STR,
	JSON_ERR_VAR_JSON,
	JSON_ERR_VAR_JSONITEM,
	JSON_ERR_PARSE_EMPTY,
	JSON_ERR_PARSE_START,
	JSON_ERR_PARSE_END,
	JSON_ERR_PARSE_OVEREND,
	JSON_ERR_PARSE_BLOCK,
	JSON_ERR_PARSE_COMMA,
	JSON_ERR_PARSE_KEY,
	JSON_ERR_PARSE_OVERKEY,
	JSON_ERR_PARSE_DOTS,
	JSON_ERR_PARSE_UNKNOWN,
	JSON_ERR_PARSE_STR,
	JSON_ERR_PARSE_INT_CHARS,
	JSON_ERR_PARSE_INT_OVERFLOW,
	JSON_ERR_PARSE_DOUBLE_CHARS,
	JSON_ERR_PARSE_DOUBLE_OVERFLOW,
	JSON_ERR_OTHER_NOMEM,//out of memory
	JSON_BUG_VAR,
	JSON_ERRNUM,
	JSON_PARSE_START = 0,
	JSON_PARSE_END,
	JSON_PARSE_KEY,
	JSON_PARSE_DOTS,
	JSON_PARSE_COMMA,
	JSON_PARSE_VALUE,
	JSON_PARSE_INT,
	JSON_PARSE_DOUBLE,
	JSON_PARSE_STRING,
	JSON_PARSE_OBJECT,
	JSON_PARSE_ARRAY,
	JSON_PARSE_SPECIAL,
};

typedef struct _s_jsonParser
{
	t_str		key;
	t_str		val;
	int64_t		line;
	int64_t		counter;
	int64_t		depth;
	int64_t		i;
	t_jsonItem	*item_stack;
	char		*buff;
	union _u_jsonSource
	{
		t_str	*str;
		int		fd;
	}	source;
	uint8_t	state;
	uint8_t	type_curr;//type of the last parsed element
	uint8_t	err_id:5;
	uint8_t	use_str:1;
	uint8_t	close_fd:1;
	uint8_t	is_ended:1;
	uint8_t	stop_read:1;
}		_t_jsonParser;

bool	_jsonParse(t_json *json, _t_jsonParser *parser);
bool	_jsonStringify(t_json *json, _t_jsonParser *parser);
bool	_jsonSetError(t_json *json, _t_jsonParser *parser, int error_id);
bool	_jsonGetError(t_json *json, _t_jsonParser *parser);
bool	_jsonInitObject(t_json *json);

//SECTION - jsonParse

bool	_setVal(t_json *json, _t_jsonParser *parser, void *val);
bool	_parseStr(t_json *json, _t_jsonParser *parser);
bool	_parseNumber(t_json *json, _t_jsonParser *parser);
bool	_setStr(t_json *json, _t_jsonParser *parser);
bool	_getChunk(_t_jsonParser *parser);
bool	_getChar(_t_jsonParser *parser, char *c);

#endif