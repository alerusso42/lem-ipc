/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ai.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:01:41 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/10 15:48:28 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

bool	B_ai_target(t_B *back)
{
	bool	is_dead;
	int		target;

	back->bfs_distance = INT_MAX;
	target = back->p_target ? back->p_target->id : -1;
	for (int i = back->p_self->id + 1; i != back->p_self->id; i++)
	{
		if (i >= back->match->player_start_num)
			i = 0;
		if (back->players[i].team == back->p_self->team)
			continue ;
		sem_wait(&back->proc->shared->s_player);
		is_dead = back->players[i].is_dead;
		sem_post(&back->proc->shared->s_player);
		if (is_dead == true)
			continue ;
		back->p_target = &back->players[i];
		if (target != i && back->proc->info.is_ai == true)
			B_pathfinding(back);
		return (true);
	}
	return (false);
}
