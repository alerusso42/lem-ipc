/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:52:17 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/06 12:36:23 by alerusso42       ###   ########.fr       */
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
		sem_wait(&proc->shared->s_map);
		ft_memcpy(map_copy, proc->map, match->map_area * sizeof(t_grid));
		// for (int i = 0; i != match->map_area; i++)
		// 	map_copy[i] = proc->map[i];
		sem_post(&proc->shared->s_map);
	}
	if (players_copy)
	{
		sem_wait(&proc->shared->s_player);
		ft_memcpy(players_copy, proc->players, match->player_start_num * sizeof(t_player));
		// for (int i = 0; i != match->player_start_num; i++)
		// 	players_copy[i] = proc->players[i];
		sem_post(&proc->shared->s_player);
	}
}
