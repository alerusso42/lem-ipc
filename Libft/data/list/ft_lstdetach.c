/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdetach.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 15:13:05 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/29 15:26:51 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "list.h"

/**
 * @brief extract a node from a list
 * 
 * @param lst ptr to node
 */
t_list	*lst_extract(t_list *lst)
{
	if (!lst)
		return (lst);
	if (lst->next)
		lst->next->prev = lst->prev;
	if (lst->prev)
		lst->prev->next = lst->next;
	lst->next = NULL;
	lst->prev = NULL;
	return (lst);
}

t_list2	*lst2_extract(t_list2 *lst)
{
	if (!lst)
		return (lst);
	lst->next = NULL;
	return (lst);
}
