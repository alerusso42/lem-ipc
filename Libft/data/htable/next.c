/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   next.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 19:38:49 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/31 15:44:58 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

static t_htable_pair	*_htable_next_from_list(t_htable *ptr);
static t_htable_pair	*_htable_next_from_arr(t_htable *ptr);
static void				_htable_sort(t_htable *ptr);

/**
 * @brief Returns the first key-value pair in the htable array.
 * 			On a next call, returns the second pair, and so on.
 * 
 * 			When all elements have been selected, NULL is returned, the 
 * 			iteration restarted.
 *
 * 			Elements order are hash-dependant. You can change the order by 
 * 			providing a compare function to ``htable_next_set_cmp``.
 * 
 * 			A htable_rehash function call reset restart the iteration.
 * 
 * @param ptr {t_htable*} ptr to the htable
 */
t_htable_pair	*htable_next(t_htable *ptr)
{
	t_htable_pair	*pair;

	if (!ptr)
		return (_htable_error(HTABLE_EINVAL, NULL), NULL);
	if (!ptr->it)
		ptr->it = ft_calloc(1, sizeof(t_htable_it));
	if (!ptr->it)
		return (_htable_error(HTABLE_NOMEM, NULL), NULL);
	if (ptr->it->type == HTABLE_IT_SORT)
		return (_htable_next_from_arr(ptr));
	if (ptr->it->data.unsort_lst)
		return (_htable_next_from_list(ptr));
	for (size_t i = ptr->it->idx; i < ptr->hash_size; i++)
	{
		if (!ptr->values[i])
			continue ;
		ptr->it->idx = i + 1;
		pair = ptr->values[i]->content;
		ptr->it->data.unsort_lst = ptr->values[i]->next;
		return (pair);
	}
	*ptr->it = (t_htable_it){0};
	return (NULL);
}

/**
 * @brief set the compare function used by ``htable_next``. The iteration
 * 			is then restarted.
 * 
 * 		the function provided will receive two **ptr to ``t_htable_pair`` 
 * 		struct:
 * 
 * ```c
 * 
typedef struct s_htable_pair
{
	char	*key;//the key used to access the element
	void	*val;//the value of the element
}		t_htable_pair;
 *```
 * 
 * the function should behave as ``strcmp``: the elements are swapped if 
 * pair1 < pair2.
 * Example:
 * 
 * ```c
 * int	cmp(t_htable_pair **p1, t_htable_pair **p2)
 * {
 * 		return (strcmp((*p1)->key), (*p2)->key));
 * }
 * 
 * htable_next_set_cmp(htable_ptr, cmp);
 * ```
 * 
 * @param ptr {t_htable *} - ptr to the htable
 * @param cmp {int(*)(t_htable_pair**,t_htable_pair**)|NULL} - function to alter
 * 				the order of the pairs returned by ``htable_next``. If NULL,
 * 				the order will be hash defined.
 */
void	htable_next_set_cmp(t_htable *ptr, int (*cmp)(t_htable_pair**,t_htable_pair**))
{
	if (!ptr)
		return ((void)_htable_error(HTABLE_EINVAL, NULL));
	if (!ptr->it)
		ptr->it = ft_calloc(1, sizeof(t_htable_it));
	if (!ptr->it)
		return ((void)_htable_error(HTABLE_NOMEM, NULL));
	if (ptr->it->data.sort_arr && ptr->it->type == HTABLE_IT_SORT)
		array_free(ptr->it->data.sort_arr);
	ptr->it->cmp = cmp;
	ptr->it->idx = 0;
	ptr->it->type = HTABLE_IT_SORT;
	if (cmp == NULL)
		ptr->it->type = HTABLE_IT_UNSORT;
}

static t_htable_pair	*_htable_next_from_list(t_htable *ptr)
{
	t_htable_pair	*pair;

	pair = ptr->it->data.unsort_lst->content;
	ptr->it->data.unsort_lst = ptr->it->data.unsort_lst->next;
	return (pair);
}

static t_htable_pair	*_htable_next_from_arr(t_htable *ptr)
{
	t_htable_pair	*pair;

	if (!ptr->it->data.sort_arr)
		_htable_sort(ptr);
	if (!ptr->it->data.sort_arr || !ptr->it->data.sort_arr[0])
		return (NULL);
	if (ptr->it->idx >= (size_t)array_getLen(ptr->it->data.sort_arr))
	{
		ptr->it->idx = 0;
		return (NULL);
	}
	pair = ptr->it->data.sort_arr[ptr->it->idx++];
	return (pair);
}

static void	_htable_sort(t_htable *ptr)
{
	if (!ptr->values)
		return ;
	ptr->it->type = HTABLE_IT_SORT;
	array_init(ptr->it->data.sort_arr, ptr->size);
	for (size_t i = 0; i < ptr->hash_size; i++)
	{
		for (t_list *curr = ptr->values[i]; curr != NULL; curr = curr->next)
			array_push(ptr->it->data.sort_arr, curr->content);
	}
	array_sort(ptr->it->data.sort_arr, ptr->it->cmp);
}
