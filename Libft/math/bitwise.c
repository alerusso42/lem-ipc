/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitwise.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:33:51 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/01 09:54:29 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>

/**
 * @brief reverse of the operation 1 << n = x.
 * 
 * @param x the result of the bitshift 1 << n
 * @return int8_t n, the value used for the left shift
 */
int8_t	shift_reverse(const uint64_t x)
{
	int64_t	n;

	n = 0;
	for (uint64_t counter = 1; counter < x && (counter & x) == 0; counter <<= 1)
		n++;
	return (n);
}
