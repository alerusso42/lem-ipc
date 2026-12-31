/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_htable.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 12:12:08 by alerusso          #+#    #+#             */
/*   Updated: 2026/02/09 15:07:44 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

#define RED 	"FF0000"
#define GREEN 	"00FF00"
#define BLUE 	"0000FF"
#define YELLOW 	"FFFF00"
#define PURPLE 	"FF00FF"
#define CYAN 	"00FFFF"
#define BLACK 	"000000"
#define WHITE 	"FFFFFF"
#define GREY 	"777777"

enum e_colors
{
	IDX_RED,
	IDX_GREEN,
	IDX_BLUE,
	IDX_YELLOW,
	IDX_PURPLE,
	IDX_CYAN,
	IDX_BLACK,
	IDX_WHITE,
	IDX_GREY,
	COLORS_NUM
};

#define COLORS_RGB	\
(const char *[])\
{\
	[IDX_RED] = RED,\
	[IDX_GREEN] = GREEN,\
	[IDX_BLUE] = BLUE,\
	[IDX_YELLOW] = YELLOW,\
	[IDX_PURPLE] = PURPLE,\
	[IDX_CYAN] = CYAN,\
	[IDX_BLACK] = BLACK,\
	[IDX_WHITE] = WHITE,\
	[IDX_GREY] = GREY,\
	[COLORS_NUM] = NULL,\
}

#define COLORS_NAME	\
(const char *[])\
{\
	[IDX_RED] = "RED",\
	[IDX_GREEN] = "GREEN",\
	[IDX_BLUE] = "BLUE",\
	[IDX_YELLOW] = "YELLOW",\
	[IDX_PURPLE] = "PURPLE",\
	[IDX_CYAN] = "CYAN",\
	[IDX_BLACK] = "BLACK",\
	[IDX_WHITE] = "WHITE",\
	[IDX_GREY] = "GREY",\
	[COLORS_NUM] = NULL,\
}

void	del(t_htable_pair *pair);

int	alloc(t_htable_pair *pair, char *key, void *val)
{
	pair->key = ft_strdup(key);
	pair->val = ft_strdup(val);
	if (!pair->key || !pair->val)
		return (del(pair), 1);
	return (0);
}

void	del(t_htable_pair *pair)
{
	FREE(pair->key);
	FREE(pair->val);
	FREE(pair);
}

int	cmp_ascii(t_htable_pair **p1, t_htable_pair **p2)
{
	return (ft_strncmp((*p1)->key, (*p2)->key, INT_MAX));
}

int	cmp_bright(t_htable_pair **p1, t_htable_pair **p2)
{
	int		b1;
	int		b2;
	char	*col1;
	char	*col2;

	b1 = 0;
	b2 = 0;
	col1 = (*p1)->val;
	col2 = (*p2)->val;
	for (int i = 0; col1[i]; i++)
	{
		if (ft_isdigit(col1[i]))
			b1 += (col1[i] - '0') * (i % 2 ? 1 : 16);
		else
			b1 += ((col1[i] - 'A' + 10) * (i % 2 ? 1 : 16));
	}
	for (int i = 0; col2[i]; i++)
	{
		if (ft_isdigit(col2[i]))
			b2 += (col2[i] - '0') * (i % 2 ? 1 : 16);
		else
			b2 += ((col2[i] - 'A' + 10) * (i % 2 ? 1 : 16));
	}
	return (b1 - b2);
}

int	main()
{
	t_htable		htable;

	if (htable_init(&htable, 3) != 0)
		return (1);
	htable.alloc = alloc;
	htable.del = del;
	htable.expand = true;
	for (int i = IDX_RED; i != COLORS_NUM; i++)
	{
		if (!COLORS_RGB[i] || !COLORS_NAME[i])
			continue ;
		htable_add(&htable, (char*)COLORS_NAME[i], (void*)COLORS_RGB[i]);
	}
	for (int i = 4; i < 120; i++)
		htable_rehash(&htable, i);
	for (int i = 120; i < 4; i--)
		htable_rehash(&htable, i);
	htable_rehash(&htable, 0);
	htable_add(&htable, "REDD", GREEN);
	if (htable_find(&htable, "REDD") == true)
		htable_del(&htable, "REDD");
	ft_printf("htable values:\n");
	for (int i = IDX_RED; i != COLORS_NUM; i++)
	{
		if (!COLORS_RGB[i] || !COLORS_NAME[i])
			continue ;
		ft_printf("%s:\t%s\n", COLORS_NAME[i], htable_get(&htable, (char *)COLORS_NAME[i]));
	}
	ft_printf("htable values using htable_next without sort:\n");
	for (t_htable_pair *pair = htable_next(&htable); pair; pair = htable_next(&htable))
		ft_printf("%s:\t%s\n", pair->key, pair->val);
	ft_printf("htable values using htable_next with ascii sort:\n");
	htable_next_set_cmp(&htable, cmp_ascii);
	for (t_htable_pair *pair = htable_next(&htable); pair; pair = htable_next(&htable))
		ft_printf("%s:\t%s\n", pair->key, pair->val);
	ft_printf("htable values using htable_next with bright sort:\n");
	htable_next_set_cmp(&htable, cmp_bright);
	for (t_htable_pair *pair = htable_next(&htable); pair; pair = htable_next(&htable))
		ft_printf("%s:\t%s\n", pair->key, pair->val);
	htable_free(&htable);
}
