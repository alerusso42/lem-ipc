/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_backend.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:33:03 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/15 15:35:47 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static void	_clean(t_B *back);

void	B_stop(t_B *back)
{
	_clean(back);
	if (back->p_self)
	{
		B_kart_pos_update(back, -1, -1);
		msg_sendAll(back->proc, MSGE_KART_DEAD, &back->id_player);
	}
	cleanup(back->proc);
	exit(back->proc->info.error || back->proc->info.warning);
}

void	B_error(t_B *back, const char *err)
{
	back->proc->info.error = true;
	debug_log(back->proc, err);
	_clean(back);
	error(back->proc, NULL);
}

void	B_warning(t_B *back, const char *err)
{
	back->proc->info.warning = true;
	debug_log(back->proc, err);
	_clean(back);
	warning(back->proc, NULL);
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

static void	_clean(t_B *back)
{
	free(back->arr_id);
	back->arr_id = NULL;
	free(back->map_bfs);
	back->map_bfs = NULL;
	lst_clear(&back->players_start_info, free);
}
