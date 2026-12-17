/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:21:17 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/17 21:25:13 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "list.h"

/**
 * @brief create a new node with content data. 
 * Data is put at the end of the list.
 * 
 * @param lst {t_list**} address to the list ptr
 * @param content {void*} ``HEAP`` data to put in the new node
 * @return {t_list* | NULL} the node with new data or NULL if the push fails 
 */
t_list	*lst_push(t_list **lst, void *content)
{
	t_list	*node;

	if (!lst)
		return (free(content), NULL);
	if (!*lst)
	{
		lst = ft_calloc(sizeof(t_list), 1);
		if (!*lst)
			return (free(content), NULL);
		(*lst)->content = content;
		return (*lst);
	}
	node = ft_calloc(sizeof(t_list), 1);
	if (!node)
		return (free(content), NULL);
	lst_back(lst, node);
	return (node);
}

/**
 * @brief create a new node with content data. 
 * Data is put at the end of the list.
 * 
 * @param lst {t_list2**} address to the list ptr
 * @param content1 {void*} ``HEAP`` data to put in the new node
 * @param content2 {void*} ``HEAP`` data to put in the new node
 * @return {t_list2* | NULL} the node with new data or NULL if the push fails 
 */
t_list2	*lst2_push(t_list2 **lst, void *content1, void *content2)
{
	t_list2	*node;

	if (!lst)
		return (free(content1), free(content2), NULL);
	if (!*lst)
	{
		lst = ft_calloc(sizeof(t_list), 1);
		if (!*lst)
			return (free(content1), free(content2), NULL);
		(*lst)->content1 = content1;
		(*lst)->content2 = content2;
		return (*lst);
	}
	node = ft_calloc(sizeof(t_list), 1);
	if (!node)
		return (free(content1), free(content2), NULL);
	lst2_back(lst, node);
	return (node);
}
