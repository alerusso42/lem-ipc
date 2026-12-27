/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 04:14:10 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/27 17:22:09 by alerusso42       ###   ########.fr       */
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
	JSON_NUMBER = 1 << 0,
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
		int:			___jsonParse_fd,\
		const char*:	___jsonParse_file,\
		char*:			___jsonParse_file,\
		t_str*:			___jsonParse_str)(ptr, source)

/**
 * @brief export a json data struct.
 * 
 * @param {t_json*} - ptr to an initialized json data struct
 * @param {int|const_char*|t_str*} - fd, path or string to the destination.
 * @returns {bool} - true with success, false with failure 
 * 					(details with jsonGetError)
 */
#define jsonStringify(ptr, source)	_Generic((source), \
		int:			___jsonStringify_fd,\
		const char*:	___jsonStringify_file,\
		char*:			___jsonStringify_file,\
		t_str*:			___jsonStringify_str)(ptr, source)

/**
 * @brief export json last error. Should be called when a json function
 * 			return false.
 * 
 * @param {t_json*} - ptr to an initialized json data struct to inspect
 * @param {int|const_char*|t_str*} - fd, path or string to the destination.
 */
#define jsonGetError(ptr, source)	_Generic((source), \
		int:			___jsonGetError_fd,\
		const char*:	___jsonGetError_file,\
		char*:			___jsonGetError_file,\
		t_str*:			___jsonGetError_str)(ptr, source)

//SECTION - utils functions

bool	___jsonParse_fd(t_json *json, int fd);
bool	___jsonParse_file(t_json *json, const char *path);
bool	___jsonParse_str(t_json *json, t_str *str);
bool	___jsonStringify_fd(t_json *json, int fd);
bool	___jsonStringify_file(t_json *json, const char *path);
bool	___jsonStringify_str(t_json *json, t_str *str);
bool	___jsonGetError_fd(t_json *json, int fd);
bool	___jsonGetError_file(t_json *json, const char *path);
bool	___jsonGetError_str(t_json *json, t_str *str);

#endif