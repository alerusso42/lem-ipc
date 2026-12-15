/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_msg.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:49:41 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/15 15:10:40 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

static void	_event_client_del(t_B *back, t_msg *msg);
static void	_event_client_quit(t_B *back, t_msg *msg);
static void	_event_client_ban(t_B *back, t_msg *msg);
static void	_event_kart_dir(t_B *back, t_msg *msg);
static void	_event_kart_dead(t_B *back, t_msg *msg);
static void	_event_kart_crash(t_B *back, t_msg *msg);
static void	_event_debug(t_B *back, t_msg *msg);

#define EVENTS_HANDLER \
(void (*[])(t_B*, t_msg*))\
{\
	[MSGE_CLIENT_DEL] = _event_client_del,\
	[MSGE_QUIT] = _event_client_quit,\
	[MSGE_BAN] = _event_client_ban,\
	[MSGE_KART_DIR] = _event_kart_dir,\
	[MSGE_KART_DEAD] = _event_kart_dead,\
	[MSGE_KART_CRASH] = _event_kart_crash,\
	[MSGE_DEBUG] = _event_debug,\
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
		else
			debug_log_int(back->proc, "Received invalid event %d", (int)msg->buff[0]);
		lst_delone(&back->proc->msg_list, free);
	}
}

static void	_event_client_del(t_B *back, t_msg *msg)
{
	bool	stop;

	(void)back, (void)msg;
	//debug_log_int(back->proc, "client %d left", *(int *)(msg->buff + 1));
	cs_lock(back->proc, S_LOCK_GEN);
	stop = back->proc->shared->n_client <= 2 && back->match->is_start == true;
	cs_unlock(back->proc, S_LOCK_GEN);
	if (stop)
		B_stop(back);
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

	(void)msg;
	id = *(int *)(msg->buff + 1);
	// debug_log_int(back->proc, "player %d dead", id);
	if (id == back->proc->id)
	{
		debug_log(back->proc, "goodbye, bros..");
		B_stop(back);
	}
	else if (back->players[id].team != back->p_self->team)
	{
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

static void	_event_debug(t_B *back, t_msg *msg)
{
	(void)back, (void)msg;//used with gdb breakpoints
}
