/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   critical_section.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:42:22 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/12 18:34:41 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/lem-ipc.h"

/**
 * @brief locks all semaphores indicated by mask, 
 * checking that a sem is not already lock by this process.
 * 
 * Mask values are:
 * ```md
 * - S_LOCK_MAP:	locks the map sem;
 * -S_LOCK_PLAYER:	locks the player sem;
 * - S_LOCK_GEN:	locks the general sem;
 * - S_LOCK_PRINT:	locks the print sem.
 * ```
 * 
 * @param proc {t_proc*} process data ptr
 * @param mask {int} a mask with all the sem to lock.
 */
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

/**
 * @brief unlocks all semaphores indicated by mask, 
 * checking that a sem is not already unlock by this process.
 * 
 * Mask values are:
 * ```md
 * - S_LOCK_MAP:	unlocks the map sem;
 * -S_LOCK_PLAYER:	unlocks the player sem;
 * - S_LOCK_GEN:	unlocks the general sem;
 * - S_LOCK_PRINT:	unlocks the print sem.
 * ```
 * 
 * @param proc {t_proc*} process data ptr
 * @param mask {int} a mask with all the sem to unlock.
 */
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

/**
 * @brief checks if the match is already started.
 * 
 * @param proc 
 * @return true if it is,
 * @return false otherwise.
 */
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
