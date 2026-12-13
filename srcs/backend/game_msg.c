/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_msg.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:49:41 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/13 16:32:49 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static void	_event_client_del(t_B *back, t_msg *msg);
static void	_event_client_quit(t_B *back, t_msg *msg);
static void	_event_client_ban(t_B *back, t_msg *msg);
static void	_event_kart_dir(t_B *back, t_msg *msg);
static void	_event_kart_dead(t_B *back, t_msg *msg);
static void	_event_kart_crash(t_B *back, t_msg *msg);

#define EVENTS_HANDLER \
(void (*[])(t_B*, t_msg*))\
{\
	[MSGE_CLIENT_DEL] = _event_client_del,\
	[MSGE_QUIT] = _event_client_quit,\
	[MSGE_BAN] = _event_client_ban,\
	[MSGE_KART_DIR] = _event_kart_dir,\
	[MSGE_KART_DEAD] = _event_kart_dead,\
	[MSGE_KART_CRASH] = _event_kart_crash,\
	[MSGE_NUM] = NULL\
}

void	B_game_msg(t_B *back)
{
	t_msg	*msg;
	void	**TEST = (void**)EVENTS_HANDLER;

	(void)TEST;
	msg_receive(back->proc);
	while (back->proc->msg_list)
	{
		msg = back->proc->msg_list->content;
		if (msg_validEvent(msg, (void**)EVENTS_HANDLER) == true)
			EVENTS_HANDLER[(int)msg->buff[0]](back, msg);
		lst_delone(&back->proc->msg_list, free);
	}
}

static void	_event_client_del(t_B *back, t_msg *msg)
{
	debug_log_int(back->proc, "client %d left", *(int *)(msg->buff + 1));
}

static void	_event_client_quit(t_B *back, t_msg *msg)
{
	(void)msg;
	debug_log(back->proc, "Request quit..");
	back->power_on = false;
}

static void	_event_client_ban(t_B *back, t_msg *msg)
{
	(void)msg;
	debug_log(back->proc, "Ban from queue..");
	B_stop(back);
}

static void	_event_kart_dead(t_B *back, t_msg *msg)
{
	int	id;
	int	cli_id;

	(void)msg;
	id = *(int *)(msg->buff + 1);
	debug_log_int(back->proc, "player %d dead", id);
	cli_id = back->players[id].client_id;
	if (id == back->proc->id)
	{
		debug_log(back->proc, "goodbye, bros..");
		B_stop(back);
	}
	else if (back->players[id].team == back->p_self->team)
		debug_log(back->proc, "BROOOOOO!😭");
	else
	{
		debug_log_int(back->proc, "Client %d is dead, LMAO", cli_id);
		if (B_ai_target(back) == false)
		{
			debug_log(back->proc, "WE WOOOOOON!");
			B_stop(back);
		}
	}
}

static void	_event_kart_dir(t_B *back, t_msg *msg)
{
	if (back->proc->info.is_ai == true)
		debug_log(back->proc, "I am AI, I do not follow human orders!");
	else
	{
		debug_log(back->proc, "Requested dir change..");
		cs_lock(back->proc, S_LOCK_PLAYER);
		back->p_self->move_dir = *(int *)(msg->buff + 1);
		cs_unlock(back->proc, S_LOCK_PLAYER);
		back->p_self->is_stop = false;
	}
}

static void	_event_kart_crash(t_B *back, t_msg *msg)
{
	(void)msg;
	timer_reset(&back->timers[TIMB_MOVE_STUN]);
}
