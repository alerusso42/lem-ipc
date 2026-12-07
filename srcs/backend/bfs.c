/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:47:10 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/07 12:01:55 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool	_bfs_search(t_B *back, int start);
static void	_add_coords(t_B *back, t_list **list, int coord, int distance);
static bool	_bfs_normalize(t_B *back, int target);
static int	_get_distance(t_B *back, int coord, int move_mask);

/*
	1.	bfs entrypoint
		-	reload map
		-	normalize map
		-	bfs_loop()
		-	draw_path()
	
	2.	bfs_loop()
		-	create	t_list*:list
		-	if coords ok: stop	
		-	add_coord()	
		-	while list:
			-	if coords invalid: 			set coord->distance = BFS_INVALID 
			-	if coords already visit:	do nothing	
			-	if coords ok:				stop
			-	else:						add_coord(&list, coord)
			-	lstdelone
		-	free lst
	
	3.	add_coord(t_list**: list, int: coord)
		-	mark coord visited
		-	lst_add nesw
		-	mark nesw distance coord->distance + 1
	
	4.	draw_path()
		-	create	int[DIRS]:direction
		-	create	int:curr_coord
		-	set curr_coord to target coord
		-	while curr_coord != my_coord
			-	set curr_coord->distance to BFS_PATH
			-	set curr_coord->val to BFS_PATH
			-	direction[DIR_NORTH] = coord_north->distance
			-	direction[DIR_EAST] = coord_east->distance
			-	direction[DIR_SOUTH] = coord_south->distance
			-	direction[DIR_WEST] = coord_west->distance
			-	set curr_coord to grid_mv_coord(curr_coord, (1 << ft_array_cmp(direction, DIRS, NULL)))
*/
//ciao

/**
 * @brief populates the t_backend::map_bfs with the best path to reach target.
 * 
 * @param back t_backend::p_target must be populated
 * @return true if the pathfinding succeed, 
 * @return false otherwise.
 */
bool	B_pathfinding(t_B *back)
{
	int	start;
	int	target;

	if (back->proc->info.is_master == false)
		return (debug_log(back->proc, "pathfinding call"), false);
	if (back->proc->info.is_ai == false)
		B_error(back, "a human player called pathfinding");
	if (!back->p_target)
		B_error(back, "called pathfinding without a target, cringe");
	if (!back->map_bfs)
		back->map_bfs = ft_calloc(1, back->proc->shared->offset_player);
	if (!back->map_bfs)
		B_error(back, "cannot init bfs map");
	grid_get_data(back->proc, back->map_bfs, NULL);
	for (int i = 0; i < back->match->map_area; i++)
	{
		if (back->map_bfs[i].id == back->p_self->id)
			start = i;
		else if (back->map_bfs[i].id == back->p_target->id)
			target = i;
		else if (back->map_bfs[i].val >= SQ_WALL && back->map_bfs[i].val <= SQ_WALL_DMG3)
		{
			back->map_bfs[i].val = BFS_INVALID;
			back->map_bfs[i].id = BFS_INVALID;
		}
		else
			back->map_bfs[i].val = BFS_FLOOR;
		back->map_bfs[i].id = 0;
	}
	back->map_bfs[start].val = BFS_START;
	back->map_bfs[start].id = 0;
	back->map_bfs[target].val = BFS_TARGET;
	if (_bfs_search(back, start) == false)
		return (false);
	return (_bfs_normalize(back, target));
}

static bool	_bfs_search(t_B *back, int start)
{
	t_list	*list_search;
	int		curr;

	list_search = NULL;
	_add_coords(back, &list_search, start, 1);
	if (list_search)
		curr = *(int *)list_search->content;
	while (list_search && back->map_bfs[curr].val != BFS_TARGET)
	{
		_add_coords(back, &list_search, start, back->map_bfs[curr].id + 1);
		back->map_bfs[curr].val = BFS_VISIT;
		lst_delone(&list_search, free);
		if (list_search)
			curr = *(int *)list_search->content;
	}
	if (!list_search)
		return (false);
	lst_clear(&list_search, free);
	return (true);
}

static void	_add_coords(t_B *back, t_list **list, int coord, int distance)
{
	int		*data;
	int		upd_coord;
	t_list	*node;

	for (int i = 0; i != POS_NUM; i++)
	{
		upd_coord = grid_mv_coord(back->proc, coord, 1 << i);
		if (upd_coord == MOVE_INVALID || \
		back->map_bfs[upd_coord].val == BFS_INVALID || \
		back->map_bfs[upd_coord].id != 0 || \
		back->map_bfs[upd_coord].val == BFS_START)
			continue ;
		back->map_bfs[upd_coord].id = distance;
		data = malloc(sizeof(int));
		if (!data)
			B_error(back, "cannot allocate space for an integer, lol");
		node = ft_calloc(1, sizeof(t_list));
		if (!node)
			B_error(back, "bfs, alloc failure");
		*data = upd_coord;
		node->content = data;
		lst_back(list, node);
	}
}

static bool	_bfs_normalize(t_B *back, int target)
{
	int	curr;
	int	direction[POS_NUM];
	int	best_dir_idx;

	curr = target;
	while (back->map_bfs[curr].val != BFS_START)
	{
		back->map_bfs[curr].val = BFS_PATH;
		direction[POS_NORTH] = _get_distance(back, curr, MOVE_NORTH);
		direction[POS_EAST] = _get_distance(back, curr, MOVE_EAST);
		direction[POS_SOUTH] = _get_distance(back, curr, MOVE_SOUTH);
		direction[POS_WEST] = _get_distance(back, curr, MOVE_WEST);
		best_dir_idx = ft_array_cmp(direction, POS_NUM, NULL);
		curr = grid_mv_coord(back->proc, curr, 1 << best_dir_idx);
	}
	return (true);
}

static int	_get_distance(t_B *back, int coord, int move_mask)
{
	int	upd_coord;

	upd_coord = grid_mv_coord(back->proc, coord, move_mask);
	if (upd_coord == -1)
		return (BFS_INVALID);
	if (back->map_bfs[upd_coord].val != BFS_START && \
	back->map_bfs[upd_coord].val != BFS_VISIT)
		return (BFS_INVALID);
	return (back->map_bfs[upd_coord].id);
}

//SECTION - debug

void	debug_drawBfs(t_proc *proc, t_grid *grid)
{
	t_match	*match;
	t_str	*str;

	if (!grid)
		return ;
	if (str_new(&str, "\n") != 0)
		return ;
	match = &proc->shared->match;
	for (int i = match->map_topl; i != match->map_area; i++)
	{
		if (i != 0 && i % match->map_x == 0)
			str_addr(str, '\n');
		if (proc->map[i].val == BFS_PATH)
			str_printf(str, "%s", "🟢");
		else if (proc->map[i].val == BFS_VISIT)
			str_printf(str, "%s", "🔴");
		else
			str_printf(str, "%s", "🧱");
	}
	debug_log_char(proc, "Bfs result:\n%s\n", str->buff);
	str_delete(str);
}

void	debug_lstPrint(t_B *back, t_list *list)
{
	t_str	*str;
	t_list	*node;

	if (!list)
		return ;
	if (str_new(&str, "\n") != 0)
		return ;
	node = list;
	str_printf(str, "Coords:\n");
	while (node)
	{
		str_printf(str, "[%d]\n", *(int *)node->content);
		node = node->next;
	}
	debug_log_char(back->proc, "%s", str->buff);
	str_delete(str);
}
