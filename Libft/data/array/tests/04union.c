/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   04union.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 13:08:47 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/24 07:31:49 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../array_private.h"
#include <stdlib.h>

#define STR_SIZE	(int)sizeof(double)

enum type
{
	STRING,	
	INT,
	FLOAT,
};

typedef struct	s_test
{
	int		type;
	int		id;
	union	s_data
	{
		char	s[STR_SIZE];
		int64_t	n_i;
		double	n_d;
	}		data;	
}		t_test;

static void	populate(t_test *node, const char *input);
static void	print(t_test *node);

int	main(int ac, char **av)
{
	t_test	*start;

	array_init(start, ac - 1);
	if (!start)
		return (printf("allocation error\n"), 1);
	for (int i = 1; i < ac; i++)
	{
		array_push(start, (t_test){0});
		start[i - 1].id = i - 1;
		populate(&start[i - 1], av[i]);		
	}
	array_exec(start, print, NULL);
	array_free(start);
}

static void	populate(t_test *node, const char *input)
{
	int		len;

	len = strlen(input);
	if (len >= 2 && input[0] == '"' && input[len - 1] == '"')
	{
		node->type = STRING;
		strlcpy(node->data.s, input, len < STR_SIZE ? len : STR_SIZE);
	}
	else if (strchr(input, '.'))
	{
		node->type = FLOAT;
		node->data.n_d = atof(input);
	}
	else
	{
		node->type = INT;
		node->data.n_i = atoi(input);
	}
}

static void	print(t_test *node)
{
	switch (node->type)
	{
		case STRING:
			printf("Node[%d] is string => %s\"\n", node->id, node->data.s);
			break;
		case FLOAT:
			printf("Node[%d] is float => %f\n", node->id, node->data.n_d);
			break;
		case INT:
			printf("Node[%d] is int => %ld\n", node->id, node->data.n_i);
			break;
	}
}
