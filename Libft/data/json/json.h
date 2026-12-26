/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 04:14:10 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/26 20:49:08 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JSON_H
# define JSON_H
# include "../../libft.h"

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

typedef struct s_json
{
	t_htable	*_tb;//string keys hash table
	int32_t		_mask;//json options (edit with jsonOpt functions).
}		t_json;

typedef struct s_jsonItem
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
}		t_jsonItem;

#endif