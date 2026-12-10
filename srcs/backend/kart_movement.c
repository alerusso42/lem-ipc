/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_movement.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:34:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/10 15:27:37 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool	_get_data(t_B *back, int *new_coord);
static void	_set_game_data(t_B *back, int p1, int p2, int coord);
static void	_upd_map(t_B *back, int coord);
static void	_check_deaths(t_B *back, int coord);
static void	_get_corners(t_B *back, int corners[], int coord);
static bool	_is_dead(t_B *back, int coord);
static void	_kill_player(t_B *back, int coord);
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
		sem_wait(&back->proc->shared->s_map);
		sem_wait(&back->proc->shared->s_player);
		_set_game_data(back, back->p_self->id, -1, coord);
		return ;
	}
	_upd_map(back, coord);
	if (back->proc->info.is_ai == true && back->p_target == NULL)
		if (B_ai_target(back) == false)
			B_stop(back);
}

static bool	_get_data(t_B *back, int *new_coord)
{
	int	chunk;

	sem_wait(&back->proc->shared->s_player);
	if (back->p_self->is_dead || back->p_self->is_stop || back->p_self->is_stun)
	{
		sem_post(&back->proc->shared->s_player);
		if (back->p_self->is_stop)
			debug_log_char(back->proc, "%s cannot move: stop", EMOJI_MAP[back->p_self->team]);
		else if (back->p_self->is_stun)
			debug_log_char(back->proc, "%s cannot move: stun", EMOJI_MAP[back->p_self->team]);
		return (false);
	}
	*new_coord = back->p_self->coord;
	back->move_dir = back->p_self->move_dir;
	sem_post(&back->proc->shared->s_player);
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

//⚠️NEEDS s_player/map locked. function release sems
//update players/map data
static void	_set_game_data(t_B *back, int p1, int p2, int coord)
{
	int		dir1;
	int		dir2;
	t_ids	ids;

	if (p2 == -1)
	{
		if (back->map[coord].val < SQ_WALL_DMG3)
			back->map[coord].val += 1;
		timer_reset(&back->timers[TIMB_MOVE_STUN]);
		back->players[p1].is_stun = true;
		sem_post(&back->proc->shared->s_player);
		sem_post(&back->proc->shared->s_map);
		ids.active = p1;
		ids.passive = coord;
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_WALL, &ids);
	}
	else
	{
		dir1 = shift_reverse(back->players[p1].move_dir);
		dir2 = shift_reverse(back->players[p2].move_dir);
		if (dir1 == (dir2 + 2) % 4)//kart going to opposite directions
		{
			back->players[p1].is_stun = true;
			back->players[p2].is_stun = true;
			sem_post(&back->proc->shared->s_player);
			sem_post(&back->proc->shared->s_map);
			ids.active = p1;
			ids.passive = p2;
			msg_sendId(back->proc, back->players[p2].client_id, MSGE_KART_CRASH, &ids);
			msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_CRASH, &ids);
		}
		else
		{
			back->players[p2].is_stop = false;
			back->players[p2].move_dir = back->p_self->move_dir;
			sem_post(&back->proc->shared->s_player);
			sem_post(&back->proc->shared->s_map);
		}
	}
}

//update map and player data
static void	_upd_map(t_B *back, int coord)
{
	bool	failure;
	bool	is_dead;
	int		id;

	failure = false;
	sem_wait(&back->proc->shared->s_map);
	sem_wait(&back->proc->shared->s_player);
	failure = back->map[coord].val != SQ_FREE;
	id = back->map[coord].id;
	if (failure == true)
	{
		_set_game_data(back, back->p_self->id, id, coord);
		return ;
	}
	//debug_log_int_int(back->proc, "Player moved from %d to %d", back->p_self->coord, coord);
	back->map[back->p_self->coord].id = -1;
	back->map[back->p_self->coord].val = SQ_FREE;
	back->map[coord].id = back->p_self->id;
	back->map[coord].val = back->p_self->team;
	back->p_self->coord = coord;
	_check_deaths(back, coord);
	is_dead = back->p_self->is_dead;
	sem_post(&back->proc->shared->s_player);
	sem_post(&back->proc->shared->s_map);
	if (is_dead == true)
		B_stop(back);
}

//⚠️NEEDS s_player/map locked
//checks and update player and surrondings alive/dead state
static void	_check_deaths(t_B *back, int coord)
{
	int	corners[8];

	_get_corners(back, corners, coord);
	if (_is_dead(back, coord))
		_kill_player(back, coord);
	for (int i = 0; i != 8; i++)
	{
		if (_is_dead(back, corners[i]))
			_kill_player(back, corners[i]);
	}
}

//fill an array of 8 elements with the coordinates of the surrondings
static void	_get_corners(t_B *back, int corners[], int coord)
{
	for (int i = 0; i != 3; i++)//above player
		corners[i] = (coord - back->match->map_x - 1) + i;
	corners[3] = coord - 1;//left player
	corners[4] = coord + 1;//right player
	for (int i = 5; i != 8; i++)//below player
		corners[i] = (coord + back->match->map_x - 1) + (i - 5);
}

//⚠️NEEDS s_player/map locked
//checks if a player is dead
static bool	_is_dead(t_B *back, int coord)
{
	int	corners[8];//number of position near squares  
	int	team_counter[INFO_TEAM_NUM];
	int	player_team;
	int	id;

	if (grid_issquare_wall(back->proc, coord) == true)
		return (false);
	id = back->map[coord].id;
	if (id == -1)
		return (false);
	if (back->players[id].is_dead == true)
		return (false);
	player_team = back->map[coord].val;
	_get_corners(back, corners, coord);
	for (int i = 0; i != INFO_TEAM_NUM; i++)
		team_counter[i] = 0;
	for (int i = 0; i != 8; i++)
	{
		if (corners[i] > back->match->map_botl || corners[i] < back->match->map_topr)
			continue ;
		if (back->map[corners[i]].val < INFO_TEAM_NUM)
			team_counter[back->map[corners[i]].val] += 1;
	}
	for (int i = 0; i != INFO_TEAM_NUM; i++)
	{
		if (i != player_team && team_counter[i] >= INFO_KART_TO_KILL)
			return (true);
	}
	return (false);
}

//⚠️NEEDS s_player/map locked
//kills a player
static void	_kill_player(t_B *back, int coord)
{
	t_player	*player;

	player = &back->players[back->map[coord].id];
	player->is_dead = true;
	back->map[coord].id = -1;
	back->map[coord].val = SQ_FREE;
	if (player->client_id == back->proc->id)
		debug_log(back->proc, "I am dead");
	else
	{
		msg_sendAll(back->proc, MSGE_KART_DEAD, &player->id);	
		debug_log_int(back->proc, "client %d is dead", player->client_id);
	}
	if (back->p_target && back->p_target->id == player->id)
		back->p_target = NULL;
}

static void	_get_dir(t_B *back)
{
	int		upd_coord;
	int		p_pos;
	bool	dir_lock;

	sem_wait(&back->proc->shared->s_map);
	p_pos = back->p_self->coord;
	sem_post(&back->proc->shared->s_map);
	if (!back->map_bfs || back->map_bfs[p_pos].id < BFS_NEAR)
	{
		if (B_pathfinding(back) == false)
			return ;
	}
	sem_wait(&back->proc->shared->s_player);
	dir_lock = back->p_self->is_dead;
	sem_post(&back->proc->shared->s_player);
	if (dir_lock)
		return ;
	sem_wait(&back->proc->shared->s_map);
	p_pos = back->p_self->coord;
	sem_post(&back->proc->shared->s_map);
	back->map_bfs[p_pos].val = BFS_VISIT;
	for (int i = 0; i != POS_NUM; i++)
	{
		upd_coord = grid_mv_coord(back->proc, p_pos, 1 << i);
		if (upd_coord == -1)
			return ;
		if (back->map_bfs[upd_coord].val == BFS_PATH)
		{
			sem_wait(&back->proc->shared->s_player);
			dir_lock = back->p_self->is_dead;
			if (dir_lock == false)
				back->p_self->move_dir = 1 << i;
			sem_post(&back->proc->shared->s_player);
		}
	}
}
