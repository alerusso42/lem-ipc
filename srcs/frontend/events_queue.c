/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_queue.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 18:29:15 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/18 21:05:10 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_event_client_new(t_F *front, t_msg *msg);
static void	_event_client_del(t_F *front, t_msg *msg);
static void	_event_quit(t_F *front, t_msg *msg);
static void	_event_start(t_F *front, t_msg *msg);
static void	_event_matchmakingData(t_F *front, t_msg *msg);
static void	_event_error(t_F *front, t_msg *msg);
static void	_event_kart_dead(t_F *front, t_msg *msg);
static void	_event_kart_crash(t_F *front, t_msg *msg);
static void	_event_kart_wall(t_F *front, t_msg *msg);
static int	_get_id(t_msg *msg);

//https://stackoverflow.com/questions/252748/how-can-i-use-an-array-of-function-pointers
#define QUEUE_HANDLER \
(void (*[])(t_F *, t_msg*))\
{\
	[MSGE_CLIENT_NEW] = _event_client_new,\
	[MSGE_CLIENT_DEL] = _event_client_del,\
	[MSGE_QUIT] = _event_quit,\
	[MSGE_START] = _event_start,\
	[MSGE_MATCHMAKING] = _event_matchmakingData,\
	[MSGE_ERROR] = _event_error,\
	[MSGE_KART_CRASH] = _event_kart_crash,\
	[MSGE_KART_WALL] = _event_kart_wall,\
	[MSGE_KART_DEAD] = _event_kart_dead,\
	[MSGE_NUM] = NULL\
}

/**
 * @brief Listens and handles messages from backend
 * 
 * @param front 
 */
void	F_events_queue(t_F *front)
{
	t_msg	*msg;

	msg_receive(front->proc);
	while (front->proc->msg_list)
	{
		msg = front->proc->msg_list->content;
		if (msg_validEvent(msg, (void**)QUEUE_HANDLER) == true)
			QUEUE_HANDLER[(int)msg->buff[0]](front, msg);	
		lst_delone(&front->proc->msg_list, free);
	}
}

//SECTION - handlers

static void	_event_client_new(t_F *front, t_msg *msg)
{
	(void)front;
	debug_log_int(front->proc, "Welcome, client %d", _get_id(msg));
}

static void	_event_client_del(t_F *front, t_msg *msg)
{
	bool	alone;

	debug_log_int(front->proc, "Client %d left", _get_id(msg));
	cs_lock(front->proc, S_LOCK_GEN);
	alone = front->proc->shared->n_client <= 1;	
	cs_unlock(front->proc, S_LOCK_GEN);
	if (alone && front->proc->info.is_ai == true)
		_event_quit(front, msg);
}

static void	_event_quit(t_F *front, t_msg *msg)
{
	(void)msg;
	front->power_on = false;
}

static void	_event_start(t_F *front, t_msg *msg)
{
	(void)msg;
	F_modeGame(front);
	debug_log(front->proc, "start game ok");
	debug_drawMap(front->proc);
	debug_drawTeams(front->proc);
	lst_clear(&front->sdl.sentence_lst, F_sentenceDestroy);
	for (int i = TEXT_SETT_END + 1; i != TEXT_GAME_END; i++)
		F_sentenceCreate(front, i);
	F_screen_resizer(front);
}

static void	_event_matchmakingData(t_F *front, t_msg *msg)
{
	if (front->info.is_playing == true)
		F_error(front, "Received event matchmakingData when playing");
	for (int i = 0; i != INFO_TEAM_NUM; i++)
		front->team_size[i] = *(int *)(msg->buff + 1 + (i * sizeof(int)));
	if (front->info.is_paused == false)
		F_sentenceUpdate(front, TEXT_TITLE_KART, NULL);
}

static void	_event_error(t_F *front, t_msg *msg)
{
	(void)front;
	debug_log_int_char(front->proc, "error from %d: \"%s\"", _get_id(msg), msg->buff + 1 + sizeof(int));
	F_sentenceUpdate(front, TEXT_TITLE_MSG, msg->buff + 1 + sizeof(int));
}

static void	_event_kart_dead(t_F *front, t_msg *msg)
{
	int	cli_id;
	int	id;
	int	team;

	if (!front->players || !front->map)
		return ;
	id = _get_id(msg);
	cli_id = front->players[id].client_id;
	team = front->players[id].team;
	debug_log_int(front->proc, "I am really sorry, client %d. Your race ends HERE", cli_id);
	MIX_PlayAudio(front->sdl.mixer, front->sdl.sounds[S_DEATH].ptr);
	front->players[id].anim_boom = front->anim;
	if (front->players[id].is_deleted == false)
	{
		front->team_size[team] -= 1;
		F_sentenceUpdate(front, TEXT_GAME_KART, NULL);
		front->players[id].is_deleted = true;
	}
}

static void	_event_kart_crash(t_F *front, t_msg *msg)
{
	if (!front->players || !front->map)
		return ;
	(void)front, (void)msg;
}

static void	_event_kart_wall(t_F *front, t_msg *msg)
{
	(void)front, (void)msg;

	//debug_log(front->proc, "KART CRASH!");
	MIX_PlayAudio(front->sdl.mixer, front->sdl.sounds[S_WALL_CRASH].ptr);
}

//SECTION - parse functions

static int	_get_id(t_msg *msg)
{
	return (*(int *)(msg->buff + 1));
}
