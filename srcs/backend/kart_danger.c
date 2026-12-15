/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_danger.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:06:48 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/15 17:07:33 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static void	_upd_danger_mask(t_B *back, int coord);

/**
 * @brief update the kart danger flags in the grid
 * 
 * @param back 
 * @param coord {int} the starting coord
 * @param delete {bool} if the kart has arrived or is leaving the square
 */
void	B_kart_danger_update(t_B *back, int coord, bool delete)
{
	int			lock_mask;
	t_player	*player;
	int			corners[8];
	int			inc;

	lock_mask = back->proc->sem_state;
	player = &back->players[back->map[coord].id];
	grid_get_corners(back->proc, corners, coord);
	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	// debug_log_int(back->proc, "update coord %d..", coord);
	for (int i = 0; i != 8; i++)
	{
		if (corners[i] == -1)
			continue ;
		inc = delete ? -1 : +1;
		back->map[corners[i]].kart_near[player->team] += inc;
		if (back->map[corners[i]].kart_near[player->team] < 0)
			back->map[corners[i]].kart_near[player->team] = 0;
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
