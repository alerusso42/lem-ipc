/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_backend.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:33:03 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/14 17:12:50 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

void	B_stop(t_B *back)
{
	free(back->arr_id);
	back->arr_id = NULL;
	free(back->map_bfs);
	back->map_bfs = NULL;
	lst_clear(&back->players_start_info, free);
	if (back->p_self)
	{
		cs_lock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
		back->map[back->p_self->coord].id = -1;
		back->map[back->p_self->coord].val = SQ_FREE;
		back->p_self->is_dead = true;
		cs_unlock(back->proc, S_LOCK_MAP | S_LOCK_PLAYER);
		msg_sendAll(back->proc, MSGE_KART_DEAD, &back->id_player);
	}
	if (back->proc->info.error)
		return (error(back->proc, NULL));
	cleanup(back->proc);
	exit(back->proc->info.error || back->proc->info.warning);
}

void	B_error(t_B *back, const char *err)
{
	back->proc->info.error = true;
	debug_log(back->proc, err);
	B_stop(back);
}

void	B_warning(t_B *back, const char *err)
{
	back->proc->info.warning = true;
	debug_log(back->proc, err);
	B_stop(back);
}

void	B_sigint(int sig)
{
	(void)sig;
	global_sigint = true;	
}

void	B_sigsegv(int sig)
{
	(void)sig;
	signal(SIGSEGV, NULL);
	ft_printf("SEGFAULT DETECTED\n\n\n\n");
	raise(SIGSEGV);
	global_sigint = true;	
}
