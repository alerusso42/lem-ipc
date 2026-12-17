/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   deep_copy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:34:13 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/17 14:39:06 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	*ft_deep_copy(void *src, int nmemb, int size)
{
	int		prod;
	void	*copy;

	prod = nmemb * size;
	if (!src || nmemb <= 0 || size <= 0 || prod / size != nmemb)
		return (NULL);
	copy = malloc(prod);
	if (!copy)
		return (NULL);
	return (ft_memcpy(copy, src, prod));
}
