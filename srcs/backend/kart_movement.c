/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_movement.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:34:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/15 14:46:57 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool	_get_data(t_B *back, int *new_coord);
static void	_set_game_data(t_B *back, int p1, int p2, int coord);
static void	_upd_map(t_B *back, int coord);
static void	_get_dir(t_B *back);

void	B_kart_move(t_B *back)
{
	int	coord;

	if (back->proc->info.is_ai == true)
		_get_dir(back);
	if (_get_data(back, &coord) == false)
		return ;
	if (grid_issquare_wall(back->proc, coord) == true)
	{
		_set_game_data(back, back->p_self->id, -1, coord);
		return ;
	}
	_upd_map(back, coord);
	if (back->proc->info.is_ai == true && back->p_target == NULL)
		if (B_ai_target(back) == false)
			B_stop(back);
}

/**
 * @brief swaps the kart coords
 * 
 * @param back 
 * @param coord1 {int | -1} start coord. -1 means "kart current position" 
 * @param coord2 {int | -1} new coord. -1 means "delete this kart"
 */
void	B_kart_pos_update(t_B *back, int coord1, int coord2)
{
	t_player	*player;
	int			lock_mask;

	lock_mask = back->proc->sem_state;
	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	if (coord1 == -1)
		coord1 = back->p_self->coord;
	player = &back->players[back->map[coord1].id];
	if (player->is_dead == true)
	{
		cs_unlock(back->proc, ~(lock_mask) & (S_LOCK_MAP | S_LOCK_PLAYER));
		return ;
	}
	back->map[coord1].val = SQ_FREE;
	back->map[coord1].id = -1;
	B_kart_danger_update(back, coord1, true);
	if (coord2 == -1)
		player->is_dead = true;
	else
	{
		back->map[coord2].val = player->team;
		back->map[coord2].id = player->id;
		player->coord = coord2;
		B_kart_danger_update(back, coord2, false);
	}
	//unlocks only if the two locks weren't already locking
	cs_unlock(back->proc, ~(lock_mask) & (S_LOCK_MAP | S_LOCK_PLAYER));
}

static bool	_get_data(t_B *back, int *new_coord)
{
	int	chunk;

	cs_lock(back->proc, S_LOCK_PLAYER);
	if (back->p_self->is_dead || back->p_self->is_stop || back->p_self->is_stun)
	{
		cs_unlock(back->proc, S_LOCK_PLAYER);
		return (false);
	}
	*new_coord = back->p_self->coord;
	back->move_dir = back->p_self->move_dir;
	cs_unlock(back->proc, S_LOCK_PLAYER);
	chunk = 0;
	if (back->move_dir & MOVE_X)
		chunk = 1;
	else if (back->move_dir & MOVE_Y)
		chunk = back->match->map_x;
	if (back->move_dir & MOVE_REVERSE)
		chunk *= -1;
	*new_coord += chunk;
	return (true);
}

//update players/map data
static void	_set_game_data(t_B *back, int p1, int p2, int coord)
{
	t_ids	ids;

	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	if (p2 == -1)//hit a wall
	{
		if (back->map[coord].val < SQ_WALL_DMG3)
			back->map[coord].val += 1;
		timer_reset(&back->timers[TIMB_MOVE_STUN]);
		back->players[p1].is_stun = true;
		cs_unlock(back->proc, S_LOCK_PLAYER | S_LOCK_MAP);
		ids.active = p1;
		ids.passive = coord;
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_WALL, &ids);
	}
	else
	{
		B_kart_push(back, coord);
		cs_unlock(back->proc, S_LOCK_PLAYER | S_LOCK_MAP);
	}
}

//update map and player data
static void	_upd_map(t_B *back, int coord)
{
	bool	failure;
	bool	is_dead;
	int		id;

	failure = false;
	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	failure = back->map[coord].val != SQ_FREE;
	id = back->map[coord].id;
	if (failure == true)
	{
		_set_game_data(back, back->p_self->id, id, coord);
		return ;
	}
	// back->map[back->p_self->coord].id = -1;
	// back->map[back->p_self->coord].val = SQ_FREE;
	// back->map[coord].id = back->p_self->id;
	// back->map[coord].val = back->p_self->team;
	// back->p_self->coord = coord;
	B_kart_pos_update(back, back->p_self->coord, coord);
	B_kart_death_check(back, coord);
	is_dead = back->p_self->is_dead;
	cs_unlock(back->proc, S_LOCK_PLAYER | S_LOCK_MAP);
	if (is_dead == true)
		B_stop(back);
}

static void	_get_dir(t_B *back)
{
	int		upd_coord;
	int		p_pos;
	bool	dir_lock;

	cs_lock(back->proc, S_LOCK_MAP);
	p_pos = back->p_self->coord;
	cs_unlock(back->proc, S_LOCK_MAP);
	if (!back->map_bfs || back->map_bfs[p_pos].id < BFS_NEAR)
	{
		if (B_pathfinding(back) == false)
			return ;
	}
	cs_lock(back->proc, S_LOCK_PLAYER);
	dir_lock = back->p_self->is_dead;
	cs_unlock(back->proc, S_LOCK_PLAYER);
	if (dir_lock)
		return ;
	cs_lock(back->proc, S_LOCK_MAP);
	p_pos = back->p_self->coord;
	cs_unlock(back->proc, S_LOCK_MAP);
	back->map_bfs[p_pos].val = BFS_VISIT;
	for (int i = 0; i != POS_NUM; i++)
	{
		upd_coord = grid_mv_coord(back->proc, p_pos, 1 << i);
		if (upd_coord == -1)
			return ;
		if (back->map_bfs[upd_coord].val == BFS_PATH)
		{
			cs_lock(back->proc, S_LOCK_PLAYER);
			back->p_self->move_dir = 1 << i;
			cs_unlock(back->proc, S_LOCK_PLAYER);
		}
	}
}
