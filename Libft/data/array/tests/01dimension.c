/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   01dimension.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:40:39 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/19 16:21:44 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <stdint.h>

void	test(void *n);

int	main(void)
{
	int	n = 42;
	int	*p = &n;

	test(&p);
}

void	test(void *n)
{
	printf("%d\n", **(int **)n);
}
