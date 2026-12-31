/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   htable_private.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 21:55:16 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/31 15:33:46 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HTABLE_INTERNAL_H
# define HTABLE_INTERNAL_H

# include "htable.h"

# define HTABLE_NPOS (size_t)-1
# if HTABLE_LOG_BOOL == true
#  define HTABLE_SWITCH_LOG(s, ...) err_printf(s, ##__VA_ARGS__);break 
#  define HTABLE_LOG(s, ...) err_printf(s, ##__VA_ARGS__)
# else
#  define HTABLE_SWITCH_LOG(s, ...) (void)0;break 
#  define HTABLE_LOG(s, ...) (void)0
# endif

enum	e_htable_it
{
	HTABLE_IT_UNSORT,
	HTABLE_IT_SORT,
};

typedef struct s_htable			t_htable;
typedef struct s_htable_pair	t_htable_pair;

typedef struct s_htable_find_data
{
	t_htable_pair	pair;
    size_t	    	i;
    t_list      	*node;
    t_list      	*head;
}	t_htable_find_val;

typedef struct s_htable_iterator
{
	union u_htable_it
	{
		t_list			*unsort_lst;
		t_htable_pair	**sort_arr;
	}		data;
	size_t	idx;
	int (*cmp)(t_htable_pair **, t_htable_pair **);
	uint8_t	type:1;
}		t_htable_it;

# define _htable_error(code, data)	__htable_error(ptr, code, data, __FUNCTION__)

int		_htable_default_alloc(t_htable_pair *pair, char *key, void *val);
void	_htable_default_del(t_htable_pair *pair);
size_t	_htable_default_hash(const char *key);
int		__htable_error(t_htable *ptr, int code, void *data, const char *caller);
int		_htable_insert(t_htable *ptr, t_htable_find_val *val);
bool	_htable_find(t_htable *ptr, const char *key, void *new_val, t_htable_find_val *val);
void	_htable_set_key_val(t_htable_find_val *val);
int 	_htable_add(t_htable *ptr, t_htable_find_val *data);
int 	_htable_replace(t_htable *ptr, t_htable_find_val *data);
void 	*_htable_get(t_htable *ptr, t_htable_find_val *data);
void 	_htable_del(t_htable *ptr, t_htable_find_val *data);

#endif