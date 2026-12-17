/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:52:17 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/17 09:31:30 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/lem-ipc.h"

/**
 * @brief checks if the square in the coord is invalid or is a wall.
 * 
 * both external and internal walls are checked.
 * @param proc 
 * @param coord 
 * @return true if it's invalid or wall; 
 * @return false otherwise.
 */
bool	grid_issquare_wall(t_proc *proc, int coord)
{
	t_match	*match;
	int		coord_x;

	match = &proc->shared->match;
	if (coord <= 0 || coord >= match->map_area)//invalid coord
		return (true);
	coord_x = coord % match->map_x;
	if (coord_x == 0)//left side
		return (true);
	if (coord_x == (match->map_x - 1))//right side
		return (true);
	if (coord >= (match->map_area - match->map_x))//bot side
		return (true);
	if (coord < match->map_x)//top side
		return (true);
	if (!match->wall_bot_r)//stop if middle wall does not exist
		return (false);
	if (coord < match->wall_bot_l || coord > match->wall_top_r)//y mid wall check
		return (false);
	if (coord_x == match->wall_off_r.x)//right middle wall
		return (true);
	if (coord_x == match->wall_off_l.x)//left middle wall
		return (true);
	return (false);
}

/**
 * @brief returns a coordinate after a movement in NORTH, EAST, SOUTH or WEST.
 * 
 * @param proc 
 * @param coord {int} coordinate
 * @param mv_mask {int} MOVE_NORTH, MOVE_EAST, MOVE_SOUTH or MOVE_WEST.
 * @return int new coordinate
 */
int	grid_mv_coord(t_proc *proc, int coord, int mv_mask)
{
	int	inc;

	inc = mv_mask & MOVE_X ? 1 : proc->shared->match.map_x;
	inc *= mv_mask & MOVE_REVERSE ? -1 : 1;
	coord += inc;
	if (coord < 0 || coord >= proc->shared->match.map_area)
		return (MOVE_INVALID);
	return (coord);
}

/**
 * @brief copies and return using semaphores the shared data into private data.
 * 
 * @param proc 
 * @param map_copy {t_grid * | NULL} ptr to a valid map_copy, or NULL to ignore 
 * @param players_copy {t_player * | NULL} same as above with t_player copy
 */
void	grid_get_data(t_proc *proc, t_grid *map_copy, t_player *players_copy)
{
	t_match	*match;

	match = &proc->shared->match;
	if (map_copy)
	{
		cs_lock(proc, S_LOCK_MAP);
		ft_memcpy(map_copy, proc->map, match->map_area * sizeof(t_grid));
		// for (int i = 0; i != match->map_area; i++)
		// 	map_copy[i] = proc->map[i];
		cs_unlock(proc, S_LOCK_MAP);
	}
	if (players_copy)
	{
		cs_lock(proc, S_LOCK_PLAYER);
		ft_memcpy(players_copy, proc->players, match->player_start_num * sizeof(t_player));
		// for (int i = 0; i != match->player_start_num; i++)
		// 	players_copy[i] = proc->players[i];
		cs_unlock(proc, S_LOCK_PLAYER);
	}
}

/**
 * @brief fill an array of 8 elements with the coordinates of the surrondings.
 * 			invalid/wall corners' coords are set to -1
 * 
 * @param proc 
 * @param corners {int[8]} array where the corners values must be put
 * @param coord {int} the coord where the coords must be calculate from
 */
void	grid_get_corners(t_proc *proc, int corners[], int coord)
{
	for (int i = 0; i != 3; i++)//above player
		corners[i] = (coord - proc->shared->match.map_x - 1) + i;
	corners[3] = coord - 1;//left player
	corners[4] = coord + 1;//right player
	for (int i = 5; i != 8; i++)//below player
		corners[i] = (coord + proc->shared->match.map_x - 1) + (i - 5);
	for (int i = 0; i != 8; i++)
	{
		if (grid_issquare_wall(proc, corners[i]) == true)
			corners[i] = -1;
	}
}

/**
 * @brief checks if a coord is in danger. Filters by team.
 * 
 * @param proc 
 * @param coord {int} the coord to check
 * @param team {int} the index of the team
 * @param grid {t_grid* | NULL} map copy to use. If NULL, the shared one is used
 * @return int 0 if danger is not detected, else a non-zero mask with the danger
 */
int	grid_isDangerous(t_proc *proc, int coord, int team, t_grid *grid)
{
	int	lock_mask;
	int	danger_mask;

	team = 1 << team;
	if (grid != NULL)
		return (grid[coord].danger & ~(team));
	lock_mask = proc->sem_state;
	cs_lock(proc, S_LOCK_MAP);
	danger_mask = proc->map[coord].danger & ~(team);
	cs_unlock(proc, ~(lock_mask) & (S_LOCK_MAP));
	return (danger_mask);
}
