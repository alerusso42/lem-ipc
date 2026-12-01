/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_movement.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:34:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/01 13:01:23 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool		_get_data(t_B *back, t_fcoord *edge, int map_id[], float *chunk);
static t_fcoord	_upd_coord(t_B *back, t_fcoord edge, int map_id[], int corner_id);
static bool		_collision_wall(t_B *back, int map_id[]);
static bool		_collision_player(t_B *back, t_fcoord edge, int map_id[]);
static void		_upd_map(t_B *back, t_fcoord edge, int map_id[]);

void	B_kart_move(t_B *back)
{
	t_fcoord	new_edge;
	float		chunk;
	int			map_id[KART_MAX_SQUARE];

	if (back->proc->info.is_master == false)
		return ;//DEBUG ONLY
	if (_get_data(back, &new_edge, map_id, &chunk) == false)
		return ;
	for (int i = 0; i < CORNER_NUM; i++)
		_upd_coord(back, new_edge, map_id, i);
	if (_collision_wall(back, map_id) == true)
		return ;
	if (_collision_player(back, new_edge, map_id) == true)
		return ;
	_upd_map(back, new_edge, map_id);
	back->corner_update = 0;
	back->p_self->move_run = true;
}

static bool	_get_data(t_B *back, t_fcoord *edge, int map_id[], float *chunk)
{
	t_fcoord	old_edge;

	sem_wait(&back->proc->shared->s_player);
	if (back->p_self->move_dead || back->p_self->move_stop || back->p_self->move_stun)
	{
		sem_post(&back->proc->shared->s_player);
		return (false);
	}
	old_edge = back->players[back->id_player].edge;
	for (int i = 0; i != KART_MAX_SQUARE; i++)
		map_id[i] = back->players[back->id_player].map_id[i];
	back->move_dir = back->p_self->move_dir;
	sem_post(&back->proc->shared->s_player);
	*edge = old_edge;
	*chunk = back->match->move_chunk;
	if (back->move_dir & MOVE_REVERSE)
		*chunk *= -1;
	if (back->move_dir & MOVE_X)
		edge->x += *chunk;
	else if (back->move_dir & MOVE_Y)
		edge->y += *chunk;
	return (true);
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

static void	_bias_edge(t_B *back, t_fcoord *edge, int map_id[], int corner_id);

/**
 * @brief updates edge and coordinates of a given player.
 * 
 * @param match ptr to match data
 * @param edge float position of the kart in the SPRITE_SIZE texture
 * @param map_id {int [4]} id of all the four kart corners
 * @param corner_id {int} uses the enum CORNER in game.h (CORNER_SW/NW/NE/SE)
 * @return t_fcoord 
 */
static t_fcoord	_upd_coord(t_B *back, t_fcoord edge, int map_id[], int corner_id)
{
	int	update;
	int	coord_inc;

	_bias_edge(back, &edge, map_id, corner_id);
	update = 0;
	coord_inc = (back->move_dir & MOVE_X) ? 1 : back->match->map_x;
	coord_inc *= (back->move_dir & MOVE_REVERSE) ? -1 : 1;
	update = back->move_dir;
	if (edge.x < 0)
	{
		edge.x = INFO_SPRITE_SIZE - edge.x;
	}
	else if (edge.x >= INFO_SPRITE_SIZE)
	{
		edge.x = 0 + (edge.x - INFO_SPRITE_SIZE);
	}
	else if (edge.y < 0)
	{
		edge.y = INFO_SPRITE_SIZE - edge.y;
	}
	else if (edge.y >= INFO_SPRITE_SIZE)
	{
		edge.y = 0 + (edge.y - INFO_SPRITE_SIZE);
	}
	else
		update = 0;
	if (update != 0)
		back->corner_update |= (1 << corner_id);
	if (update & CORNERS[corner_id])
		map_id[corner_id] += coord_inc;
	else if (update != 0)
		map_id[corner_id] -= coord_inc;
	return (edge);
}

//correct the left high corner of the kart square to the current corner
static void	_bias_edge(t_B *back, t_fcoord *edge, int map_id[], int corner_id)
{
	(void)back;
	const int	size = (INFO_SPRITE_SIZE / 2);

	if (CORNERS[corner_id] & MOVE_NORTH)
		edge->y -= size;
	if (CORNERS[corner_id] & MOVE_EAST)
		edge->x += size;
	if (corner_id == CORNER_NW && map_id[CORNER_NW] != map_id[CORNER_SW])
		edge->y += size;
	else if (corner_id == CORNER_SE && map_id[CORNER_SE] != map_id[CORNER_SW])
		edge->x -= size;
	else if (corner_id == CORNER_NE && map_id[CORNER_NE] != map_id[CORNER_SW])
	{
		edge->x -= size;
		edge->y -= size;
	}
}

static bool	_collision_wall(t_B *back, int map_id[])
{
	t_ids	ids;

	for (int i = 0; i != CORNER_NUM; i++)
	{
		if ((back->corner_update & (1 << i)) == 0)
			continue ;
		if (grid_issquare_wall(back->proc, map_id[i]) == true)
		{
			back->corner_update = 0;
			ids.active = back->id_player;
			ids.passive = 0;
			msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_BUMP, &ids);
			back->timers[TIMB_MOVE].freeze = true;
			back->timers[TIMB_MOVE_PUSH].freeze = true;
			timer_reset(&back->timers[TIMB_MOVE_STUN]);
			sem_wait(&back->proc->shared->s_player);
			back->p_self->move_run = false;
			back->p_self->move_stun = true;
			sem_post(&back->proc->shared->s_player);
			return (true);
		}
	}
	return (false);
}

static void		_find_edges(t_fcoord edge_sw, t_fcoord edges[]);
static t_player	*_check_one(t_B *back, t_fcoord edges[], int coord);

/*
	NORTH[0] =	NW[1], NE[2]
	EAST[1]  =	NE[2], SE[3]
	SOUTH[2] =	SE[3], SW[0]
	WEST[3]	 =	SW[0], NW[1]
	
	formula:
	corner_id = ((move_id + 1) % 4), ((move_id + 2) % 4)
	also, corner[1] == OPPOSITE[move_id]
*/
static bool		_collision_player(t_B *back, t_fcoord edge, int map_id[])
{
	t_player	*other;
	int			corner[2];
	t_fcoord	edges[CORNER_NUM];
	t_ids		ids;

	corner[0] = (shift_reverse(back->p_self->move_dir) + 1) % CORNER_NUM;
	corner[1] = (shift_reverse(back->p_self->move_dir) + 2) % CORNER_NUM;
	_find_edges(edge, edges);
	sem_wait(&back->proc->shared->s_map);
	sem_wait(&back->proc->shared->s_player);
	other = _check_one(back, edges, map_id[corner[0]]);
	if (other == NULL && map_id[corner[0]] != map_id[corner[1]])
		other = _check_one(back, edges, map_id[corner[1]]);
	if (other == NULL)
	{
		sem_post(&back->proc->shared->s_player);
		sem_post(&back->proc->shared->s_map);
		return (false);
	}
	back->corner_update = 0;
	ids.active = back->id_player;
	ids.passive = other->id;
	if ((1 << corner[1]) == other->move_dir || \
	other->move_stun == true)//frontal accident/hit stunned kart
	{
		back->p_self->move_run = false;
		back->p_self->move_stun = true;
		other->move_run = false;
		other->move_stun = true;
		sem_post(&back->proc->shared->s_player);
		sem_post(&back->proc->shared->s_map);
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_CRASH, &ids);
		msg_sendId(back->proc, other->client_id, MSGE_KART_CRASH, &ids);
		back->timers[TIMB_MOVE].freeze = true;
		back->timers[TIMB_MOVE_PUSH].freeze = true;
		timer_reset(&back->timers[TIMB_MOVE_STUN]);
	}
	else
	{
		other->move_dir = back->p_self->move_dir;
		sem_post(&back->proc->shared->s_player);
		sem_post(&back->proc->shared->s_map);
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_BUMP, &ids);
		msg_sendId(back->proc, other->client_id, MSGE_KART_BUMP, &ids);
	}
	sem_post(&back->proc->shared->s_player);
	sem_post(&back->proc->shared->s_map);
	return (true);
}

static void	_find_edges(t_fcoord edge_sw, t_fcoord edges[])
{
	edges[CORNER_SW].x = edge_sw.x;
	edges[CORNER_SW].y = edge_sw.y;
	edges[CORNER_NW].x = edge_sw.x;
	edges[CORNER_NW].y = edge_sw.y - (INFO_SPRITE_SIZE / 2);
	edges[CORNER_NE].x = edge_sw.x + (INFO_SPRITE_SIZE / 2);
	edges[CORNER_NE].y = edge_sw.y - (INFO_SPRITE_SIZE / 2);
	edges[CORNER_SE].x = edge_sw.x + (INFO_SPRITE_SIZE / 2);
	edges[CORNER_SE].y = edge_sw.y;
}

//check if two player have bumped themselves
/*
	._____. NE
	|     |
	|	  |
	|_____.
	SW

	When two squares collides? 
	Given squares S1 and S2, S1 collides in S2 
	when at least one of its vertex is:
	-	> S2[SW]
	-	< S2[NE]
*/
static t_player	*_check_one(t_B *back, t_fcoord edges[], int coord)
{
	t_player	*other;
	t_fcoord	other_edge_ne;

	for (int i = 0; i != KART_MAX_SQUARE; i++)
	{
		other = &back->players[back->map[coord].ids[i]];
		if (other->id == -1 || other->id == back->id_player)
			continue ;
		other_edge_ne.x = other->edge.x + (INFO_SPRITE_SIZE / 2);
		other_edge_ne.y = other->edge.y - (INFO_SPRITE_SIZE / 2);
		for (int j = 0; j != CORNER_NUM; j++)
		{
			if (edges[j].x > other->edge.x && edges[j].y < other->edge.y && \
			edges[j].x > other_edge_ne.x && edges[j].y < other_edge_ne.y)
				return (other);
		}
	}
	return (NULL);
}

static bool	_is_coord_unique(int map_id[], int corner_id, int val);

//update map and player data
static void	_upd_map(t_B *back, t_fcoord edge, int map_id[])
{
	edge = _upd_coord(back, edge, map_id, CORNER_SW);
	sem_wait(&back->proc->shared->s_map);
	sem_wait(&back->proc->shared->s_player);
	back->p_self->edge = edge;
	for (int i = 0; i != CORNER_NUM; i++)
	{
		back->p_self->map_id[i] = map_id[i];
		if ((back->corner_update & (1 << i)) == 0)
			continue ;
		for (int j = 0; j != KART_MAX_SQUARE; j++)//find first free id
		{
			if (back->map[map_id[i]].ids[j] != -1)
				continue ;
			if (_is_coord_unique(back->map[map_id[i]].ids, -1, back->id_player) == true)
				back->map[map_id[i]].ids[j] = back->id_player;
			break ;
		}
		for (int j = 0; j != KART_MAX_SQUARE; j++)//find occupied id in map
		{
			if (back->map[map_id[(i + 2) % 2]].ids[j] != back->id_player)
				continue ;
			if (_is_coord_unique(map_id, i, map_id[i]) == true)
				back->map[map_id[(i + 2) % 2]].ids[j] = -1;
			break ;
		}
	}
	sem_post(&back->proc->shared->s_player);
	sem_post(&back->proc->shared->s_map);
}

//checks that in the int [] array player ids are only put/deleted once
static bool	_is_coord_unique(int map_id[], int corner_id, int val)
{
	for (int i = 0; i != CORNER_NUM; i++)
	{
		if (i != corner_id && map_id[i] == val)
			return (false);
	}
	return (true);
}
