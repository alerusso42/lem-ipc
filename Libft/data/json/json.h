/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 04:14:10 by alerusso42        #+#    #+#             */
/*   Updated: 2027/01/01 18:45:14 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JSON_H
# define JSON_H
# include "../../libft.h"
# include <fcntl.h>

typedef struct s_json		t_json;
typedef struct s_jsonItem	t_jsonItem;
typedef struct s_htable		t_htable;

enum e_json
{
	JSON_INT = 1 << 0,
	JSON_DOUBLE = 1 << 1,
	JSON_BOOL = 1 << 2,
	JSON_STRING = 1 << 3,
	JSON_OBJECT = 1 << 4,
	JSON_NULL = 1 << 5,
	JSON_ARRAY = 1 << 6,
	JSON_NUM_TYPES = 7,
};

struct s_json
{
	t_htable	*_tb;//string keys hash table
	int64_t		_mask;//json options (edit with jsonOpt functions).
};

struct s_jsonItem
{
	union json_data	
	{
		int64_t		n_int;
		double		n_double;
		bool		n_bool;
		t_str		*str;
		t_json		*object;
		t_jsonItem	*array_items;
		int64_t		*array_int;
		double		*array_double;
		bool		*array_bool;
		t_str		*array_str;
		t_json		*array_object;
	}				_data;//stored data, to get with the jsonGet function
	int32_t			_mask;//item type and options (edit with jsonOpt functions).
};

//SECTION - public functions

/**
 * @brief import and populate a json data struct.
 * 			Elements can then be accessed with ``jsonGetData``.
 * 
 * @param {t_json*} - ptr to a json data struct (may be unitialized)
 * @param {int|const_char*|t_str*} - fd, path or string to the json buffer.
 * @returns {bool} - true with success, false with failure 
 * 					(details with jsonGetError)
 */
#define jsonParse(ptr, source)	_Generic((source), \
		int:			_jsonParse_fd,\
		const char*:	_jsonParse_file,\
		char*:			_jsonParse_file,\
		t_str*:			_jsonParse_str)(ptr, source)

/**
 * @brief export a json data struct.
 * 
 * @param {t_json*} - ptr to an initialized json data struct
 * @param {int|const_char*|t_str*} - fd, path or string to the destination.
 * @returns {bool} - true with success, false with failure 
 * 					(details with jsonGetError)
 */
#define jsonStringify(ptr, source)	_Generic((source), \
		int:			_jsonStringify_fd,\
		const char*:	_jsonStringify_file,\
		char*:			_jsonStringify_file,\
		t_str*:			_jsonStringify_str)(ptr, source)

/**
 * @brief export json last error. Should be called when a json function
 * 			return false.
 * 
 * @param {t_json*} - ptr to an initialized json data struct to inspect
 * @param {int|const_char*|t_str*} - fd, path or string to the destination.
 */
#define jsonGetError(ptr, source)	_Generic((source), \
		int:			_jsonGetError_fd,\
		const char*:	_jsonGetError_file,\
		char*:			_jsonGetError_file,\
		t_str*:			_jsonGetError_str)(ptr, source)

void	*jsonFree(t_json *json);

//SECTION - utils functions

bool	_jsonParse_fd(t_json *json, int fd);
bool	_jsonParse_file(t_json *json, const char *path);
bool	_jsonParse_str(t_json *json, t_str *str);
bool	_jsonStringify_fd(t_json *json, int fd);
bool	_jsonStringify_file(t_json *json, const char *path);
bool	_jsonStringify_str(t_json *json, t_str *str);
bool	_jsonGetError_fd(t_json *json, int fd);
bool	_jsonGetError_file(t_json *json, const char *path);
bool	_jsonGetError_str(t_json *json, t_str *str);

#endif