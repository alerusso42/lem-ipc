// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   matrix.c                                           :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: alerusso <alessandro.russo.frc@gmail.co    +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2026/03/22 22:18:19 by alerusso          #+#    #+#             */
// /*   Updated: 2026/03/22 23:03:24 by alerusso         ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

#include "../../libft.h"

/*
	Always return NULL
*/
void	*free_matrix(void **matrix)
{
	int	index;

	index = 0;
	if (!matrix)
		return (NULL);
	while (matrix[index])
	{
		if (matrix[index])
			FREE(matrix[index]);
		matrix[index] = NULL;
		++index;
	}
	if (matrix)
		FREE(matrix);
	return (NULL);
}

/*
	Always return NULL
*/
void	*free_three_d_matrix(void ***matrix)
{
	int	index_one;
	int	index_two;

	index_one = 0;
	if (!matrix)
		return (NULL);
	while (matrix[index_one])
	{
		index_two = 0;
		while (matrix[index_one][index_two])
		{
			FREE(matrix[index_one][index_two]);
			matrix[index_one][index_two] = NULL;
			++index_two;
		}
		FREE(matrix[index_one]);
		matrix[index_one] = NULL;
		++index_one;
	}
	FREE(matrix);
	return (NULL);
}
