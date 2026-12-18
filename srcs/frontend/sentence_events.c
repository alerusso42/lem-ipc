/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sentence_events.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:06:52 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/18 17:16:07 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_sEventTitle_name(t_F *front, t_sentence *sentence);
static void	_sEventTitle_start(t_F *front, t_sentence *sentence);

#define SENTENCE_EVENT	\
(void(*[])(t_F *, t_sentence*))\
{\
	[TEXT_TITLE_NAME] = _sEventTitle_name,\
	[TEXT_TITLE_START] = _sEventTitle_start,\
	[TEXT_TITLE_SETTINGS] = _sEventTitle_name,\
	[TEXT_TITLE_MSG] = _sEventTitle_name,\
	[TEXT_TITLE_KART] = _sEventTitle_name,\
	[TEXT_SETT_LIST] = _sEventTitle_name,\
	[TEXT_SETT_SAVE] = _sEventTitle_name,\
	[TEXT_SETT_RESUME] = _sEventTitle_name,\
	[TEXT_GAME_SETTINGS] = _sEventTitle_name,\
	[TEXT_GAME_MSG] = _sEventTitle_name,\
	[TEXT_GAME_KART] = _sEventTitle_name,\
	[TEXT_PAUSE_RESUME] = _sEventTitle_name,\
	[TEXT_PAUSE_EXIT] = _sEventTitle_name,\
	[TEXT_GLOBAL_FPS] = _sEventTitle_name,\
	[TEXT_END] = NULL\
}

void	F_sentenceSetEvent(t_sentence *sentence)
{
	sentence->event = SENTENCE_EVENT[sentence->id];
}

static void	_sEventTitle_name(t_F *front, t_sentence *sentence)
{
	(void)sentence;
	MIX_PlayAudio(front->sdl.mixer, front->sdl.sounds[S_DEATH].ptr);
	F_sentenceUpdate(front, TEXT_TITLE_MSG, "Please press start game..");
}

static void	_sEventTitle_start(t_F *front, t_sentence *sentence)
{
	(void)sentence;
	msg_sendId(front->proc, MSGID_MASTER, MSGE_START, NULL);
	debug_log(front->proc, "request matchmaking done.");
}
