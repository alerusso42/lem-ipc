/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 04:14:10 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/25 20:22:26 by alerusso42       ###   ########.fr       */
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
	t_htable	*tb;
}		t_json;

#endif