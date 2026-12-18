/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:27:03 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/18 20:36:47 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/lem-ipc.h"

static void	_parse_info(t_proc *proc, void *data);
static void	_parse_id(t_proc *proc, void *data);
static void	_parse_id2(t_proc *proc, void *data);
static void	_parse_int4(t_proc *proc, void *data);
static void	_parse_byte(t_proc *proc, void *data);
static void	_parse_newid(t_proc *proc, void *data);
static void	_parse_string(t_proc *proc, void *data);

#define MSG_PARSER \
(void (*[])(t_proc*, void*))\
{\
	[MSGE_INVALID] = NULL,\
	[MSGE_CLIENT_NEW] = _parse_info,\
	[MSGE_CLIENT_DEL] = _parse_id,\
	[MSGE_QUIT] = _parse_id,\
	[MSGE_START] = _parse_id,\
	[MSGE_MATCHMAKING] = _parse_int4,\
	[MSGE_ERROR] = _parse_string,\
	[MSGE_ID_ASK] = _parse_id,\
	[MSGE_ID_RECEIVE] = _parse_newid,\
	[MSGE_KART_DEAD] = _parse_newid,\
	[MSGE_KART_WALL] = _parse_id2,\
	[MSGE_KART_CRASH] = _parse_id2,\
	[MSGE_KART_DIR] = _parse_byte,\
	[MSGE_NUM] = NULL\
}

/**
 * @brief saves in proc->msg_list a list with the received messages
 * 
 * @param proc 
 */
void	msg_receive(t_proc *proc)
{
	t_list	*node;
	t_msg	*msg;

	lst_clear(&proc->msg_list, free);
	while (msgrcv(proc->msg_fd, &proc->msg, BUFF_LEN, proc->id, IPC_NOWAIT) > 0)
	{
		msg = malloc(sizeof(t_msg));
		if (!msg)
			return ;
		ft_memcpy(msg, &proc->msg, sizeof(t_msg));
		node = lst_new(msg);
		if (!node)
			return (free(msg));
		lst_back(&proc->msg_list, node);
	}
}

/**
 * @brief send a message to client id, managing data parsing
 * 
 * @param proc {t_proc *} process data
 * @param id {int } id of the desired client (1=frontend)
 * @param msg_type {enum e_msg_event} see MSGE enum of messages 
 * @param data {void * | NULL} ptr with data to parse
 */
void	msg_sendId(t_proc *proc, int id, int msg_type, void *data)
{
	(void)data;
	if (id == proc->id)
		return ;
	proc->msg.mtype = id;
	proc->msg.buff[0] = msg_type;
	if (msg_validEvent(&proc->msg, (void**)MSG_PARSER) == true)
		MSG_PARSER[msg_type](proc, data);
	msgsnd(proc->msg_fd, &proc->msg, BUFF_LEN, IPC_NOWAIT);
	proc->msg.mtype = proc->id;
}

/**
 * @brief send a message to all clients, managing data parsing
 * 
 * @param proc {t_proc *} process data
 * @param msg_type {enum e_msg_event} see MSGE enum of messages 
 * @param data {void * | NULL} ptr with data to parse
 */
void	msg_sendAll(t_proc *proc, int msg_type, void *data)
{
	int	high_id;

	if (!proc->shared || proc->msg_fd < 0 || !proc->id)
		return (debug_log(proc, "$Mcannot send msg$Z"));
	cs_lock(proc, S_LOCK_GEN);
	high_id = proc->shared->id_highest;
	cs_unlock(proc, S_LOCK_GEN);
	for (int i = 1; i != high_id + 1; i++)
		msg_sendId(proc, i, msg_type, data);
}

bool	msg_validEvent(t_msg *msg, void **events)
{
	int	i;

	if (!msg)
		return (false);
	i = *(msg->buff);
	if (i <= MSGE_INVALID || i >= MSGE_NUM)
		return (false);
	else if (!events[i])
		return (false);
	return (true);
}

static void	_parse_id(t_proc *proc, void *data)
{
	(void)data;
	ft_memcpy(proc->msg.buff + 1, &proc->id, sizeof(int));
}

static void	_parse_id2(t_proc *proc, void *data)
{
	ft_memcpy(proc->msg.buff + 1, data, sizeof(t_ids));
}

static void	_parse_int4(t_proc *proc, void *data)
{
	ft_memcpy(proc->msg.buff + 1, data, sizeof(int) * 4);
}

static void	_parse_newid(t_proc *proc, void *data)
{
	ft_memcpy(proc->msg.buff + 1, data, sizeof(int));
}

static void	_parse_byte(t_proc *proc, void *data)
{
	ft_memcpy(proc->msg.buff + 1, data, sizeof(int8_t));
}

static void	_parse_info(t_proc *proc, void *data)
{
	(void)data;
	_parse_id(proc, NULL);
	ft_memcpy(proc->msg.buff + 1 + sizeof(int), &proc->info, sizeof(t_info));
}

static void	_parse_string(t_proc *proc, void *data)
{
	_parse_id(proc, NULL);
	ft_strlcpy(proc->msg.buff + 1 + sizeof(int), (char *)data, BUFF_LEN - 2);	
}
