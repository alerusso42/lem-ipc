/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   json_private.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 20:21:50 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/26 20:38:22 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef JSON_PRIVATE
# define JSON_PRIVATE
#include "json.h"

/*
	Bit expaination for mask (Default value is zero for each bit).
    ___________________________________________________________________________
	|name       | bits   | description                                         |
	|--------------------------------------------------------------------------|
	|type       | {0-7}  | the item data type                                  |
	|array_type | {8-14} | the array elements data type (if type != array, 0)  |
	|ownership  | {15}   | if 0, jsonFree free data; else the user must do it. |                |
	|own_set    | {16}   | if bit OWN has been set or not.                     |
	|array_mode | {17}   | if 0, array fields are jsonItem; else are raw data  |
	|--------------------------------------------------------------------------|
*/
enum e_jsonPrivate
{
	JSON_MASK_OFFSET_OPT =	(JSON_NUM_TYPES * 2) + 1,
	JSON_MASK_TYPES = 		(1 << JSON_NUM_TYPES) - 1,
	JSON_MASK_TYPES_ARR =	((JSON_MASK_TYPES + 1) << JSON_NUM_TYPES) - 1,
	JSON_MASK_OWN =			(1 << (JSON_MASK_OFFSET_OPT)),//1 if owned by user
	JSON_MASK_OWN_SET =		(1 << (JSON_MASK_OFFSET_OPT + 1)),//if OWN is set
	JSON_MASK_ARRAY_MODE =	(1 << (JSON_MASK_OFFSET_OPT + 2)),//array mode
};

#endif