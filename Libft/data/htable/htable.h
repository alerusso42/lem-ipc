/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   htable.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 21:55:16 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/31 15:33:31 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HTABLE_H
# define HTABLE_H

# include "../../libft.h"
# include <stdbool.h>

# define HTABLE_LOG_BOOL true
# define DEFAULT_SEED 42UL
# define HTABLE_EXPAND_CHUNK 1.5
# define HTABLE_EXPAND_TRIGGER 0.75

typedef struct s_list				t_list;
typedef struct s_htable				t_htable;
typedef struct s_htable_pair		t_htable_pair;
typedef struct s_htable_iterator	t_htable_it;

/**
 *## Hash table
 *### description
- stored data like a hash table.
- keys are unique. When adding a new key that already exists:
	`htable_add`		returns error HTABLE_EXIST
	`htable_replace`	clears old val if exists, then save new val
- hasher function can be set by changing the variable `hasher`
  default is murmurhash
- a delete function can be set by changing the variable `del`
  default: 	keys are freed with free
  			values are not freed
  EXAMPLE:
  void	del(t_htable_pair *pair){free(key), custom_free(val), free(pair);}
  htable.del = del;
  the delete function is called when:
  `htable_clear` method is called
  `htable_erase` method is called
  a critical error occured (htable->fail set)
- same for the alloc function
  EXAMPLE:
  int	alloc(t_htable_pair *pair, char *key, void *val)
  {
	pair->key = strdup(key), pair->val = custom_allocator(val);
	if (!pair->key || !pair->val){free(key), custom_free(val), return 1;}
	return 0;	
  }
  htable.alloc = alloc;
 *### variables
`hasher`	a ptr to the function that hash the keys {size_t(*)(const char*)}
`alloc`		a ptr to the function that alloc t_htable_pair 
			{(t_htable_pair*, char *key, void *val))}
`del`		a ptr to the function that free t_htable_pair {void(*)(t_htable_pair*)}
`values`	an array of values (list of element that collides)
`size`		total number of element in the htable
`hash_size`	size of the data array
`fail`		bool true if a critical error occured
 *### methods
 * |Action         |Function Prototype                                      |
 * |:--------------|:-------------------------------------------------------|
 * |:--------------|:-------------------------------------------------------|
 * | alloc data    | `int htable_init(t_htable *ptr, size_t hash_size)`		  	|
 * | free data     | `void htable_free(t_htable *ptr)`						  	|
 * | clear data    | `void htable_clear(t_htable *ptr)`						  	|
 * | key exists?   | `bool htable_find(t_htable *ptr, const char *key)`			|
 * | add key if new| `int htable_add(t_htable *ptr, char *key, void *new_val)`	|
 * | add key       | `int htable_replace(t_htable *ptr, char *key, void *new_val)`|
 * | get value     | `void *htable_get(t_htable *ptr, char *key)`			      	|
 * | delete key    | `void htable_del(t_htable *ptr, char *key)`				  	|
 * |:------------..|:-------------------------------------------------------|
 */
struct s_htable
{
	size_t(*hasher)(const char*);
	int(*alloc)(t_htable_pair*, char *key, void *val);
	void(*del)(t_htable_pair*);
	t_list			**values;
	t_htable_it		*it;//used with htable_iter
	size_t			size;//total number of elements
	size_t			hash_size;
	uint8_t			expand:1;//if 1, table expands (+performance, -memory)
	uint8_t			fail:1;
};

/*
-	accessed from t_htable::values by keys
-	t_list *values store a list of t_htable_pair
-	these values' keys collide
-	key is the char * used to access t_htable::values
-	val is the ptr of the data
*/
typedef struct s_htable_pair
{
	char	*key;
	void	*val;
}		t_htable_pair;

enum e_htable_ret_codes
{
	HTABLE_OK,
	HTABLE_SECTION_ERROR,
	HTABLE_EXIST,
	HTABLE_NOTFOUND,
	HTABLE_EINVAL,
	HTABLE_BUG,
	HTABLE_SECTION_CRITICAL,
	HTABLE_INIT_EINVAL,
	HTABLE_NOMEM,
};

int 			htable_init(t_htable *ptr, size_t hash_size);
void 			htable_free(t_htable *ptr);
void 			htable_clear(t_htable *ptr);
bool			htable_find(t_htable *ptr, const char *key);
int 			htable_add(t_htable *ptr, const char *key, void *new_val);
int 			htable_replace(t_htable *ptr, const char *key, void *new_val);
void 			*htable_get(t_htable *ptr, const char *key);
void 			htable_del(t_htable *ptr, const char *key);
int				htable_rehash(t_htable *ptr, size_t hs);
t_htable_pair	*htable_next(t_htable *ptr);
void			htable_next_set_cmp(t_htable *ptr, int (*cmp)(t_htable_pair**,t_htable_pair**));


#endif