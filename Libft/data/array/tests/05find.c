/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   05find.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 15:37:25 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 10:08:08 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../array_private.h"
#include <stdlib.h>

static void	print(char **val);
static int	find(char **val, const char *arg);
static inline char	*get(void *ptr);

int	main(int ac, char **av, char **env)
{
	char	**arr_env;

	if (!env)
		return (printf("no env\n"));
	printf("\x1b[32mFind the first occurence of argv[1] in env\x1b[0m\n");
	array_init(arr_env, 64);
	array_setOtherData(arr_env, av[1]);
	for (int i = 0; env[i]; i++)
	{
		array_push(arr_env, env[i]);
	}
	if (ac == 1)
		array_exec(arr_env, print, NULL);
	else
		printf("Searched: %s\nFound: %s\n", av[1], get(array_findPtr(arr_env, find)));		
	array_free(arr_env);
}

static void	print(char **val)
{
	(void)val;
	printf("%s\n", *val);
}

static int	find(char **val, const char *arg)
{
	if (!*val)
		return (0);
	return (strstr(*val, arg) != NULL);
}

static inline char	*get(void *ptr)
{
	return (!ptr ? NULL : *(void **)ptr);
}
