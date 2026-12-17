/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_push.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:58:01 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/17 10:03:31 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool	_opposite_dir_check(t_B *back, int coord);
static void	_stun_karts(t_B *back, int coord_start, int coord_end, int chunk);
static void	_move_karts(t_B *back, int coord_start, int coord_end, int chunk);

/**
 * @brief manages the push chain.
 * 			->[R][R][G][B][][]...	=	[][R][R][G][B][]...
 *	
 * When a kart push another, all kart on the same line are pushed istantly.
 * What happens when a kart push another depends on what the last kart hits.
 * Here's all possible scenarios:
 * ```md
 * | Last kart hits..  | Representation           | Effect                     |
 * | ----------------- | ------------------------ | -------------------------- |
 * | FREE SQUARE       | ->[R][G][ ]  =[ ][R][G]  | karts moves 1 unit forward |
 * | A TRAP //TODO     | ->[R][G][X]  =[ ][R][X]  | Same, but last kart dies   |
 * | A WALL            | ->[R][G][W]  ={R}{G}{W}  | Karts became stunned       |
 * |*OPPOSITE DIR KART | ->[R][G][B]<-={R}{G}{B}  | Same                       |
 * ```
 * *: a kart going to the opposite direction STOPS the push chain.
 * Every kart in the chain which team is different than the first one, 
 * skip the turn //TODO
 * 
 * @param back 
 * @param curr_coord the coord where the push chain starts.
 */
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

//stun all karts in the chain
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

//move all karts in the chain
static void	_move_karts(t_B *back, int coord_start, int coord_end, int chunk)
{
	int			coord_next;
	int			tmp;

	tmp = coord_end;
	coord_next = coord_end;
	do
	{
		coord_end -= chunk;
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
