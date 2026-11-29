/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_movement.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:34:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/11/29 19:42:03 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static t_fcoord	_upd_coord(t_match *match, t_fcoord edge, int map_id[], int corner_id);

void	B_kart_move(t_B *back)
{
	t_fcoord	old_edge;
	t_fcoord	new_edge;
	float		chunk;
	int			map_id[KART_MAX_SQUARE];

	if (back->proc->info.move_dead || back->proc->info.move_stop || back->proc->info.move_stun)
		return ;
	sem_wait(&back->proc->shared->s_player);
	old_edge = back->players[back->id_player].edge;
	for (int i = 0; i != KART_MAX_SQUARE; i++)
		map_id[i] = back->players[back->id_player].map_id[i];
	sem_post(&back->proc->shared->s_player);
	new_edge = old_edge;
	chunk = back->match->move_chunk;
	if (back->proc->info.move_dir & MOVE_REVERSE)
		chunk *= -1;
	if (back->proc->info.move_dir & MOVE_X)
		new_edge.x += chunk;
	else if (back->proc->info.move_dir & MOVE_Y)
		new_edge.y += chunk;
	for (int i = 0; i < CORNER_NUM; i++)
		_upd_coord(back->match, new_edge, map_id, i);
	//_simulate_square()
}

/*
	x = 12
		[x]
	[x]		[x]
		[x]
---------------------
	x = 12
		[x]
	[11]	[x]
		[x]
*/

/**
 * @brief updates edge and coordinates of a given player.
 * 
 * @param match ptr to match data
 * @param edge float position of the kart in the SPRITE_SIZE texture
 * @param map_id {int [4]} id of all the four kart corners
 * @param corner_id {int} uses the enum CORNER in game.h (CORNER_SW/NW/NE/SE)
 * @return t_fcoord 
 */
static t_fcoord	_upd_coord(t_match *match, t_fcoord edge, int map_id[], int corner_id)
{
	int	update;
	int	corner_mask;
	int	coord_inc;

	update = 0;
	corner_mask = CORNERS[corner_id];
	if (corner_mask & MOVE_NORTH)
		edge.y -= (INFO_SPRITE_SIZE / 2);
	if (corner_mask & MOVE_EAST)
		edge.x += (INFO_SPRITE_SIZE / 2);
	coord_inc = (corner_mask & MOVE_X) ? 1 : match->map_x;
	coord_inc *= (corner_mask & MOVE_REVERSE) ? -1 : 1;
	if (edge.x < 0)
	{
		edge.x = INFO_SPRITE_SIZE - edge.x;
		update = MOVE_WEST;
	}
	else if (edge.x >= INFO_SPRITE_SIZE)
	{
		edge.x = 0 + (edge.x - INFO_SPRITE_SIZE);
		update = MOVE_EAST;
	}
	else if (edge.y < 0)
	{
		edge.y = INFO_SPRITE_SIZE - edge.y;
		update = MOVE_NORTH;
	}
	else if (edge.y >= INFO_SPRITE_SIZE)
	{
		edge.y = 0 + (edge.y - INFO_SPRITE_SIZE);
		update = MOVE_SOUTH;
	}
	if (update & corner_mask)
		map_id[corner_id] += coord_inc;
	else if (update != 0)
		map_id[corner_id] -= coord_inc;
	return (edge);
}
