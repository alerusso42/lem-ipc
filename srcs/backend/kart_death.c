/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_death.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:21:22 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/17 10:33:50 by alerusso         ###   ########.fr       */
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
	return (is_dead != 0);
}

//⚠️NEEDS s_player/map locked
//kills a player
static void	_kill_player(t_B *back, int coord)
{
	t_player	*player;

	player = &back->players[back->map[coord].id];
	if (player->coord == -1)
		B_error(back->proc, "Fatal: bad coord given to kill_player");
	if (back->proc->id == player->client_id)
		debug_log(back->proc, "killing myself...");
	else
		debug_log_int_int(back->proc, "killing player %d(pos %d)...", player->id, coord);
	debug_drawTeams(back->proc);
	debug_drawMap(back->proc);
	for (int i = 0; i != 4; i++)
		debug_log_char_int(back->proc, "kart: %s|%d", EMOJI_MAP[i], back->map[coord].kart_near[i]);
	B_kart_pos_update(back, coord, -1);
	msg_sendAll(back->proc, MSGE_KART_DEAD, &player->id);	
	if (player->client_id == back->proc->id)
	{
		debug_log(back->proc, "suicide executed. Goodbye.");
	}
	else
	{
		debug_log_int(back->proc, "client %d is dead", player->client_id);
	}
	if (back->p_target && back->p_target->id == player->id)
		back->p_target = NULL;
}
