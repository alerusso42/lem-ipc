/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   critical_section.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:42:22 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/12 18:10:19 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/lem-ipc.h"

void	cs_lock(t_proc *proc, int mask)
{
	if (!proc->shared)
		return (debug_log(proc, "ERROR: unitialized data in cs_lock\n\n"));
	if ((mask & S_LOCK_MAP) && !(proc->sem_state & S_LOCK_MAP))
		sem_wait(&proc->shared->s_map);
	if ((mask & S_LOCK_PLAYER) && !(proc->sem_state & S_LOCK_PLAYER))
		sem_wait(&proc->shared->s_player);
	if ((mask & S_LOCK_GEN) && !(proc->sem_state & S_LOCK_GEN))
		sem_wait(&proc->shared->s_gen);
	if ((mask & S_LOCK_PRINT) && !(proc->sem_state & S_LOCK_PRINT))
		sem_wait(&proc->shared->s_print);
	proc->sem_state |= (mask & S_ALL_LOCK);
}

void	cs_unlock(t_proc *proc, int mask)
{
	if (!proc->shared)
		return (debug_log(proc, "ERROR: unitialized data in cs_unlock\n\n"));
	if ((mask & S_LOCK_PRINT) && (proc->sem_state & S_LOCK_PRINT))
		sem_post(&proc->shared->s_print);
	if ((mask & S_LOCK_GEN) && (proc->sem_state & S_LOCK_GEN))
		sem_post(&proc->shared->s_gen);
	if ((mask & S_LOCK_PLAYER) && (proc->sem_state & S_LOCK_PLAYER))
		sem_post(&proc->shared->s_player);
	if ((mask & S_LOCK_MAP) && (proc->sem_state & S_LOCK_MAP))
		sem_post(&proc->shared->s_map);
	proc->sem_state &= ~(mask & S_ALL_LOCK);
}

bool	cs_isMatchStart(t_proc *proc)
{
	bool	is_start;

	if (!proc->shared)
	{
		proc->info.error = true;
		debug_log(proc, "called cs_isMatchStart without initialization");
		return (true);
	}
	cs_lock(proc, S_LOCK_GEN);
	is_start = proc->shared->match.is_close || proc->shared->match.is_start;
	cs_unlock(proc, S_LOCK_GEN);
	return (is_start);
}
