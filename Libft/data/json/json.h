/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 04:14:10 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/25 11:26:58 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JSON_H
# define JSON_H
# include "../../libft.h"

enum e_json
{
	JSON_NUMBER,
	JSON_DOUBLE,	
	JSON_BOOL,
	JSON_STRING,
	JSON_ARRAY,	
	JSON_OBJECT,	
	JSON_NULL,
	JSON_NUM_TYPES	
};

typedef struct s_json
{
	t_htable	*tb;
}		t_json;

#endif