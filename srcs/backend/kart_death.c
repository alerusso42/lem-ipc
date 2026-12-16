/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_death.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:21:22 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/16 16:14:32 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

// static void	_get_corners(t_B *back, int corners[], int coord);
static bool	_is_dead(t_B *back, int coord);
static void	_kill_player(t_B *back, int coord);

//⚠️NEEDS s_player/map locked
//checks and update player and surrondings alive/dead state
void	B_kart_death_check(t_B *back, int coord)
{
	int	corners[8];

	grid_get_corners(back->proc, corners, coord);
	if (_is_dead(back, coord))
		_kill_player(back, coord);
	for (int i = 0; i != 8; i++)
	{
		if (_is_dead(back, corners[i]))
			_kill_player(back, corners[i]);
	}
}

// //fill an array of 8 elements with the coordinates of the surrondings
// static void	_get_corners(t_B *back, int corners[], int coord)
// {
// 	for (int i = 0; i != 3; i++)//above player
// 		corners[i] = (coord - back->match->map_x - 1) + i;
// 	corners[3] = coord - 1;//left player
// 	corners[4] = coord + 1;//right player
// 	for (int i = 5; i != 8; i++)//below player
// 		corners[i] = (coord + back->match->map_x - 1) + (i - 5);
// }

//⚠️NEEDS s_player/map locked
//checks if a player is dead
static bool	_is_dead(t_B *back, int coord)
{
	t_player	*player;
	int			id;
	int			is_dead;

	if (coord == -1)
		return (false);
	id = back->map[coord].id;
	if (id == -1)
		return (false);
	player = &back->players[id];
	if (player->is_dead == true)
		return (false);
	is_dead = back->map[coord].danger & ~(1 << player->team);
	// debug_log_int(back->proc, "Check coord: %d", coord);
	// debug_log_char(back->proc, "team: %s", EMOJI_MAP[player->team]);
	// debug_log_int(back->proc, "danger: %d", back->map[coord].danger);
	// debug_log_int(back->proc, "is_dead: %d", is_dead);
	// for (int i = 0; i != 4; i++)
	// {
	// 	debug_log_char_int(back->proc, "kart: %s|%d", EMOJI_MAP[i], back->map[coord].kart_near[i]);
		
	// }
	return (is_dead != 0);
	// int	corners[8];//number of position near squares  
	// int	team_counter[INFO_TEAM_NUM];
	// int	player_team;
	// int	id;

	// if (grid_issquare_wall(back->proc, coord) == true)
	// 	return (false);
	// id = back->map[coord].id;
	// if (id == -1)
	// 	return (false);
	// if (back->players[id].is_dead == true)
	// 	return (false);
	// player_team = back->map[coord].val;
	// grid_get_corners(back->proc, corners, coord);
	// for (int i = 0; i != INFO_TEAM_NUM; i++)
	// 	team_counter[i] = 0;
	// for (int i = 0; i != 8; i++)
	// {
	// 	if (corners[i] > back->match->map_botl || corners[i] < back->match->map_topr)
	// 		continue ;
	// 	if (back->map[corners[i]].val < INFO_TEAM_NUM)
	// 		team_counter[back->map[corners[i]].val] += 1;
	// }
	// for (int i = 0; i != INFO_TEAM_NUM; i++)
	// {
	// 	if (i != player_team && team_counter[i] >= INFO_KART_TO_KILL)
	// 		return (true);
	// }
	// return (false);
}

//⚠️NEEDS s_player/map locked
//kills a player
static void	_kill_player(t_B *back, int coord)
{
	t_player	*player;

	player = &back->players[back->map[coord].id];
	if (player->coord == -1)
	{
		debug_log(back->proc, "wtf kill_player???");
		raise(SIGSEGV);
	}
	if (back->proc->id == player->client_id)
		debug_log(back->proc, "killing myself...");
	else
		debug_log_int_int(back->proc, "killing player %d(pos %d)...", player->id, coord);
	debug_drawTeams(back->proc);
	debug_drawMap(back->proc);
	for (int i = 0; i != 4; i++)
	{
		debug_log_char_int(back->proc, "kart: %s|%d", EMOJI_MAP[i], back->map[coord].kart_near[i]);
	}
	B_kart_pos_update(back, coord, -1);
	if (player->client_id == back->proc->id)
	{
		debug_log(back->proc, "suicide executed. Goodbye.");
	}
	else
	{
		msg_sendAll(back->proc, MSGE_KART_DEAD, &player->id);	
		debug_log_int(back->proc, "client %d is dead", player->client_id);
	}
	if (back->p_target && back->p_target->id == player->id)
		back->p_target = NULL;
}
