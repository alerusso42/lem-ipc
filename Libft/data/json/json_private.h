/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json_private.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 20:21:50 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/25 20:32:27 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JSON_PRIVATE
# define JSON_PRIVATE
#include "json.h"

//mask:	{0...7}=data type|{8...14}=array data type|
enum e_jsonPrivate
{
	JSON_MASK_OFFSET_TYPE =	(JSON_NUM_TYPES * 2),
	JSON_MASK_TYPES = 		(1 << JSON_NUM_TYPES) - 1,
	JSON_MASK_TYPES_ARR =	(1 << JSON_MASK_OFFSET_TYPE) - 1 - JSON_MASK_TYPES,
	JSON_MASK_OFFSET_OWN =	JSON_MASK_OFFSET_TYPE + 1,//1 if owned by user
	JSON_MASK_OFFSET_OWNL,//1 if OWN is set by the user,
	JSON_MASK_OFFSET_ARRM,//array mode. 0 is eterogeneous, 1 homogeneous.
};

#endif