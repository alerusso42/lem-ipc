/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_push.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:58:01 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/15 12:01:25 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool	_opposite_dir_check(t_B *back, int coord);
static void	_stun_karts(t_B *back, int coord_start, int coord_end, int chunk);
static void	_move_karts(t_B *back, int coord_start, int coord_end, int chunk);

void	B_kart_push(t_B *back, int curr_coord)
{
	int		last_coord;
	int		chunk;
	bool	stun_chain;

	stun_chain = true;
	chunk = (back->move_dir & MOVE_X) ? 1 : back->match->map_x;
	chunk *= (back->move_dir & MOVE_REVERSE) ? -1 : 1;
	last_coord = curr_coord;
	curr_coord -= chunk;
	cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
	while ((grid_issquare_wall(back->proc, last_coord)) == false)
	{
		if (back->map[last_coord].val == SQ_FREE)
		{
			stun_chain = false;
			break ;
		}
		if (_opposite_dir_check(back, last_coord) == true)
			break ;
		last_coord += chunk;
	}
	if (stun_chain == true)
		_stun_karts(back, curr_coord, last_coord, chunk);
	else
		_move_karts(back, curr_coord, last_coord, chunk);
	cs_unlock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
}

//check if a kart in a chain is going towards karts dir
static bool	_opposite_dir_check(t_B *back, int coord)
{
	int			dir1;
	int			dir2;
	t_player	*player;

	player = &back->players[back->map[coord].id];
	dir1 = shift_reverse(back->move_dir);
	dir2 = shift_reverse(player->move_dir);
	if (dir1 == (dir2 + 2) % 4)//kart going to opposite directions
		return (true);
	return (false);
}

static void	_stun_karts(t_B *back, int coord_start, int coord_end, int chunk)
{
	t_ids	ids;
	int		cli_id;

	ids.active = back->proc->id;
	if (back->map[coord_end].val >= SQ_WALL && \
	back->map[coord_end].val <= SQ_WALL_DMG3)
	{
		if (back->map[coord_end].val < SQ_WALL_DMG3)
			back->map[coord_end].val += 1;
		ids.passive = coord_end;
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_WALL, &ids);
	}
	coord_end += chunk;
	do
	{
		coord_end -= chunk;
		ids.passive = back->map[coord_end].id;
		back->players[ids.passive].is_stun = true;
		cli_id = back->players[ids.passive].client_id;
		if (cli_id == back->proc->id)
			timer_reset(&back->timers[TIMB_MOVE_STUN]);
		msg_sendId(back->proc, cli_id, MSGE_KART_CRASH, &ids);
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_CRASH, &ids);
	}
	while (coord_end != coord_start);
}

static void	_move_karts(t_B *back, int coord_start, int coord_end, int chunk)
{
	int			coord_next;
	int			tmp;

	tmp = coord_end;
	coord_next = coord_end;
	do
	{
		coord_end -= chunk;
		// player = &back->players[back->map[coord_end].id];
		// back->map[coord_end].val = SQ_FREE;
		// back->map[coord_end].id = -1;
		// back->map[coord_next].val = player->team;
		// back->map[coord_next].id = player->id;
		B_kart_pos_update(back, coord_end, coord_next);
		coord_next = coord_end;
	}
	while (coord_end != coord_start);
	coord_end = tmp;
	while (coord_end != coord_start)
	{
		B_kart_death_check(back, coord_end);
		coord_end -= chunk;
	}
}
