/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_death.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:21:22 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/14 17:14:24 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static void	_get_corners(t_B *back, int corners[], int coord);
static bool	_is_dead(t_B *back, int coord);
static void	_kill_player(t_B *back, int coord);

//⚠️NEEDS s_player/map locked
//checks and update player and surrondings alive/dead state
void	B_kart_death_check(t_B *back, int coord)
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
	{
		debug_log(back->proc, "I am dead");
	}
	else
	{
		msg_sendAll(back->proc, MSGE_KART_DEAD, &player->id);	
		debug_log_int(back->proc, "client %d is dead", player->client_id);
	}
	if (back->p_target && back->p_target->id == player->id)
		back->p_target = NULL;
}
