/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:47:10 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/05 17:04:12 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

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