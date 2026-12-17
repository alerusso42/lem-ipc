/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_danger.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:06:48 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/17 09:28:13 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static void	_upd_danger_mask(t_B *back, int coord);
static void	TEST(t_B *back, int team);

/**
 * @brief update the kart danger flags in the grid
 * 
 * @param back 
 * @param coord {int} the starting coord
 * @param delete {bool} if the kart has arrived or is leaving the square
 */
void	B_kart_danger_update(t_B *back, t_player *player, bool delete)
{
	int			lock_mask;
	int			corners[8];
	int			inc;

	grid_get_corners(back->proc, corners, player->coord);
	lock_mask = back->proc->sem_state;
	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	if (player->coord == -1)
	{
		debug_log(back->proc, "wtf man");
		raise(SIGSEGV);
	}
	if (player->coord == 0)
		return (cs_unlock(back->proc, ~(lock_mask) & (S_LOCK_MAP | S_LOCK_PLAYER)));
	// debug_log_int(back->proc, "update coord %d..", coord);
	for (int i = 0; i != 8; i++)
	{
		if (corners[i] == -1)
			continue ;
		inc = delete ? -1 : +1;
		back->map[corners[i]].kart_near[player->team] += inc;
		if (back->map[corners[i]].kart_near[player->team] < 0)
		{
			debug_log_char_int(back->proc, "info from %s::%d", EMOJI_MAP[back->p_self->team], back->id_player);
			debug_log_char_int(back->proc, "to %s::%d", EMOJI_MAP[player->team], player->id);
			debug_log_int_int(back->proc, "coord %d, corner %d: $Mkart near fatal corruption$Z", player->coord, corners[i]);
			ft_printf("corners: ");
			for (int j = 0; j != 8; j++)
				ft_printf("%d|", corners[j]);
			ft_printf("\n");
			TEST(back, player->team);
			B_warning(back, "kart near fatal corruption");
		}
	}
	for (int i = 0; i != 8; i++)
	{
		if (corners[i] != -1)
			_upd_danger_mask(back, corners[i]);
	}
	cs_unlock(back->proc, ~(lock_mask) & (S_LOCK_MAP | S_LOCK_PLAYER));
}

static void	_upd_danger_mask(t_B *back, int coord)
{
	for (int i = 0; i != INFO_TEAM_NUM; i++)
	{
		if (back->map[coord].kart_near[i] >= INFO_KART_TO_KILL)
			back->map[coord].danger |= (1 << i);
		else
			back->map[coord].danger &= ~(1 << i);
	}
}

//print a representation of every team player danger. 
void	debug_drawDanger(t_B *back, int team)
{
	static const char	*dirs[] = {"north-west", "north", "north-east", "left", "right", "south-left", "south", "south-right", NULL};	
	int			lock_mask;
	int			corners[8];
	t_player	*player;
	STR(str, "");

	(void)TEST;
	lock_mask = back->proc->sem_state;
	str_printf(&str, "data for team %s\n", EMOJI_MAP[team]);
	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	for (int i = back->match->team_offset[team]; i != back->match->team_offset[team + 1]; i++)
	{
		str_printf(&str, "$Mdata for player$Z %d\n", i);
		player = &back->players[i];
		str_printf(&str, "center: coord %d(%s), kart near: {", player->coord, EMOJI_MAP[player->team]);
		for (int k = 0; k != INFO_TEAM_NUM; k++)
			str_printf(&str, "%s:%d, ", EMOJI_MAP[k], back->map[player->coord].kart_near[k]);
		str_printf(&str, "$<2}\n");
		grid_get_corners(back->proc, corners, player->coord);
		for (int j = 0; j != 8; j++)
		{
			if (corners[j] != -1)
			{
				str_printf(&str, "$Y-----------------------$Z\n");
				str_printf(&str, "%s: coord %d(%s), kart near: {", dirs[j], corners[j], EMOJI_MAP[back->map[corners[j]].val]);
				for (int k = 0; k != INFO_TEAM_NUM; k++)
					str_printf(&str, "%s:%d, ", EMOJI_MAP[k], back->map[corners[j]].kart_near[k]);
				str_printf(&str, "$<2}\n");
			}
		}
	}
	cs_unlock(back->proc, ~(lock_mask) & (S_LOCK_MAP | S_LOCK_PLAYER));
	debug_log(back->proc, str.buff);
}

static void	TEST(t_B *back, int team)
{
	if (team < INFO_TEAM_NUM)
	{
		debug_drawMap(back->proc);
		return (debug_drawDanger(back, team));
	}
	for (int i = 0; i != INFO_TEAM_NUM; i++)
	{
		debug_drawMap(back->proc);
		debug_drawDanger(back, i);
	}
}
