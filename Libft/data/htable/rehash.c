/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rehash.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 11:08:50 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/29 21:06:11 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "htable_private.h"

static void	_move_node(t_htable *ptr, t_list **table, size_t hs, t_list *node);
static void	_update_data(t_htable *ptr, t_list **table, size_t hs);

/**
 * @brief rehash all elements in the htable, allocating and populating a new
 * 			array for the data. MUST be used if the hasher function is changed
 * 			after htable_init, and should be used to efficiently split the
 * 			elements in the array (for example, if size surpass hash_size).
 * 
 * 			if t_table::extend is set to 1, every time a new element is
 * 			inserted, the library automatically calls this function when
 * 			needed.
 * 
 * @param ptr {t_htable*}		ptr to the htable
 * @param hash_size {size_t} new maximum value of the hasher function.
 * @return int zero if succeed, else one of the following error values:
 * 	```	
 * 		``HTABLE_EINVAL``:	one of the parameter is not valid
 * 		``HTABLE_NOMEM``:	a memory allocation fails (this frees the htable)
 * ```
 */
int	htable_rehash(t_htable *ptr, size_t hash_size)
{
	size_t	n_elem;
	t_list	**table;
	t_list	*next;

	if (hash_size <= 0 || !ptr)
		return (_htable_error(HTABLE_EINVAL, NULL));
	n_elem = 0;
	table = ft_calloc(hash_size + 1, sizeof(t_list *));
	if (!table)
		return (_htable_error(HTABLE_NOMEM, NULL));
	for (size_t i = 0; i != ptr->hash_size; i++)
	{
		for (t_list *node = ptr->values[i]; node != NULL;)
		{
			next = node->next;
			_move_node(ptr, table, hash_size, node);
			node = next;
			if (++n_elem == ptr->size)
				return (_update_data(ptr, table, hash_size), 0);
		}
	}
	free(table);
	return (_htable_error(HTABLE_BUG, "arr_size corruption"));
}

static void	_move_node(t_htable *ptr, t_list **table, size_t hs, t_list *node)
{
	t_list	*node_ptr;
	size_t	index_new;

	node_ptr = lst_extract(node);
	index_new = \
	ptr->hasher(((t_htable_pair *)node_ptr->content)->key) % hs;
	lst_back(&table[index_new], node_ptr);
}

static void	_update_data(t_htable *ptr, t_list **table, size_t hs)
{
	free(ptr->values);
	ptr->values = table;
	ptr->hash_size = hs;
}
