/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_movement.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:34:27 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/02 16:53:18 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static bool	_get_data(t_B *back, t_fcoord *edge, int map_id[], float *chunk);
static void	_bias_edges(t_B *back, t_fcoord edges[], int map_id[]);
static void	_upd_coord(t_B *back, t_fcoord *edge, int map_id[], int corner_id);
static bool	_collision_wall(t_B *back, int map_id[]);
static bool	_collision_player(t_B *back, t_fcoord edges[], int map_id[]);
static void	_upd_map(t_B *back, t_fcoord edge, int map_id[]);

void	B_kart_move(t_B *back)
{
	t_fcoord	edges[CORNER_NUM];
	float		chunk;
	int			map_id[KART_MAX_SQUARE];
	static int	DEBUG;

	if (back->proc->info.is_master == false)
		return ;//DEBUG ONLY
	if (_get_data(back, &edges[CORNER_SW], map_id, &chunk) == false)
		return ;
	debug_log_int(back->proc, "DEBUG: %d", ++DEBUG);
	debug_log_int(back->proc, "1 value of NE: %d", map_id[CORNER_NE]);
	debug_log_int_int(back->proc, "edge: x[%d]y[%d]", edges[CORNER_SW].x, edges[CORNER_SW].y);
	if (map_id[2] == 12)
		debug_log(back->proc, "");
	_bias_edges(back, edges, map_id);
	debug_log_int_int(back->proc, "bias edge: x[%d]y[%d]", edges[CORNER_NE].x, edges[CORNER_NE].y);
	debug_log_int(back->proc, "2 value of NE: %d", map_id[CORNER_NE]);
	debug_log_int(back->proc, "2 value of NE: %d", map_id[CORNER_NE]);
	for (int i = 0; i < CORNER_NUM; i++)
	{
		_upd_coord(back, &edges[i], map_id, i);
		if (i == 2)
		{
			debug_log_int(back->proc, "3 value of NE: %d", map_id[CORNER_NE]);
			debug_log_int_int(back->proc, "upd edge: x[%d]y[%d]", edges[CORNER_NE].x, edges[CORNER_NE].y);
		}
		if (map_id[i] < 0 || map_id[i] >= back->match->map_area)
			B_error(back, "map_id set to invalid values");
		if (i == 2 && map_id[2] > 20)
			B_error(back, "WROOOONG");
	}
	if (_collision_wall(back, map_id) == true)
		return ;
	if (_collision_player(back, edges, map_id) == true)
		return ;
	_upd_map(back, edges[CORNER_SW], map_id);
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

//correct the NW/NE/SE corners edges, when they have different map_ids than SW
static void	_bias_edges(t_B *back, t_fcoord edges[], int map_id[])
{
	int	map_x;

	(void)back;
	map_x = back->match->map_x;
	for (int i = 1; i != CORNER_NUM; i++)
	{
		edges[i] = edges[CORNER_SW];
		if (CORNERS[i] & MOVE_NORTH)
			edges[i].y -= (INFO_SPRITE_SIZE / 2);
		if (CORNERS[i] & MOVE_EAST)
			edges[i].x += (INFO_SPRITE_SIZE / 2);
		if (map_id[i] == map_id[CORNER_SW])
			continue ;
		if (map_id[i] == map_id[CORNER_SW] - 1 || \
		map_id[i] == map_id[CORNER_SW] - 1 + map_x)//corner[i] left sw
			edges[i].x += INFO_SPRITE_SIZE;
		else if (map_id[i] == map_id[CORNER_SW] + 1 || \
		map_id[i] == map_id[CORNER_SW] + 1 - map_x)//corner[i] right sw
			edges[i].x -= INFO_SPRITE_SIZE;
		if (map_id[i] < map_id[CORNER_SW] - 1)//corner[i] down sw
			edges[i].y += INFO_SPRITE_SIZE;
		else if (map_id[i] > map_id[CORNER_SW] + 1)//corner[i] up sw
			edges[i].y -= INFO_SPRITE_SIZE;
	}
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

/**
 * @brief updates edge and coordinates of a given player.
 * 
 * @param match ptr to match data
 * @param edge {float} corner position of the kart in the SPRITE_SIZE texture
 * @param map_id {int [4]} id of all the four kart corners
 * @param corner_id {int} uses the enum CORNER in game.h (CORNER_SW/NW/NE/SE)
 * @return t_fcoord 
 */
static void	_upd_coord(t_B *back, t_fcoord *edge, int map_id[], int corner_id)
{
	int	coord_inc;

	if (edge->x < 0)
	{
		edge->x = INFO_SPRITE_SIZE + edge->x;
	}
	else if (edge->x >= INFO_SPRITE_SIZE)
	{
		edge->x = 0 + (edge->x - INFO_SPRITE_SIZE);
	}
	else if (edge->y < 0)
	{
		edge->y = INFO_SPRITE_SIZE + edge->y;
	}
	else if (edge->y >= INFO_SPRITE_SIZE)
	{
		edge->y = 0 + (edge->y - INFO_SPRITE_SIZE);
	}
	else
		return ;
	back->corner_update |= (1 << corner_id);
	coord_inc = (back->move_dir & MOVE_X) ? 1 : back->match->map_x;
	coord_inc *= (back->move_dir & MOVE_REVERSE) ? -1 : 1;
	map_id[corner_id] += coord_inc;
}

static bool	_collision_wall(t_B *back, int map_id[])
{
	t_ids	ids;

	if (grid_issquare_wall(back->proc, map_id[CORNER_SW]) == true || \
	grid_issquare_wall(back->proc, map_id[CORNER_SE]) == true)
	{
		debug_log_int_int(back->proc, "FROZEN WITH SW[%d], NW[%d]", map_id[0], map_id[1]);
		debug_log_int_int(back->proc, "FROZEN WITH NE[%d], SE[%d]", map_id[2], map_id[3]);
		debug_log(back->proc, "I hit a wall ($CLOL$Z)");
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
	return (false);
}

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
static bool		_collision_player(t_B *back, t_fcoord edges[], int map_id[])
{
	t_player	*other;
	int			corner[2];
	t_ids		ids;

	corner[0] = (shift_reverse(back->p_self->move_dir) + 1) % CORNER_NUM;
	corner[1] = (shift_reverse(back->p_self->move_dir) + 2) % CORNER_NUM;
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
	debug_log_int_int(back->proc, "ME: SW[%d], NW[%d]", map_id[0], map_id[1]);
	debug_log_int_int(back->proc, "ME: NE[%d], SE[%d]", map_id[2], map_id[3]);
	debug_log_int_int(back->proc, "OTHER: SW[%d], NW[%d]", map_id[0], map_id[1]);
	debug_log_int_int(back->proc, "OTHER: NE[%d], SE[%d]", map_id[2], map_id[3]);
	debug_log_int_int(back->proc, "MY_EDGES: x[%d], y[%d]", (int)edges[0].x, (int)edges[0].y);
	debug_log_int_int(back->proc, "OT_EDGES: x[%d], y[%d]", (int)other->edge.x, (int)other->edge.y);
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
		debug_log_int(back->proc, "Oh no, I crushed into %d kart ($CLMAO$Z)", other->client_id);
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
		debug_log_int(back->proc, "I have pushed %d ($CXDXD$Z)", other->client_id);
		msg_sendId(back->proc, MSGID_FRONT, MSGE_KART_BUMP, &ids);
		msg_sendId(back->proc, other->client_id, MSGE_KART_BUMP, &ids);
	}
	sem_post(&back->proc->shared->s_player);
	sem_post(&back->proc->shared->s_map);
	return (true);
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
