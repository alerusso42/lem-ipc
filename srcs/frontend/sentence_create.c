/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sentence_create.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 19:54:05 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/18 17:15:10 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_handle_content(t_F *front, t_sentence *sentence);
static void	_setText(t_F *front, t_sentence *sentence, const char *s);
static void	_load_texture(t_F *front, t_sentence *sentence);
static void	_sentence_error(t_F *front, t_sentence *sentence, const char *err);

/**
 * @brief display a text (to implement better)
 * 
 * @param front 
 * @param id {int(e_text)} the id from e_text enum
 */
void	F_sentenceCreate(t_F *front, int id)
{
	t_sentence	*sentence;

	if (id < 0 || id >= TEXT_END)
		F_error(front, "Bug: Received a sentence with wrong id");
	sentence = ft_calloc(1, sizeof(t_sentence));
	if (!sentence)
		return (F_error(front, "Fatal: sentence allocation error"));
	sentence->id = id;
	sentence->color.a = 255;
	sentence->color.r = (TEXT_FLAG[id] & TEXT_FLAG_RED) ? 0 : 255;
	sentence->color.g = (TEXT_FLAG[id] & TEXT_FLAG_GREEN) ? 0 : 255;
	sentence->color.b = (TEXT_FLAG[id] & TEXT_FLAG_BLUE) ? 0 : 255;
	sentence->box_color.a = (TEXT_FLAG[id] & TEXT_FLAG_BOX) ? 255 : 0;
	sentence->box_color.r = (TEXT_FLAG[id] & TEXT_FLAG_RED) ? 255 : 0;
	sentence->box_color.g = (TEXT_FLAG[id] & TEXT_FLAG_GREEN) ? 255 : 0;
	sentence->box_color.b = (TEXT_FLAG[id] & TEXT_FLAG_BLUE) ? 255 : 0;
	sentence->box_enable = (TEXT_FLAG[id] & TEXT_FLAG_BOX) ? true : false;
	str_delete(sentence->str);
	if (str_new(&sentence->str, "") == 1)
		_sentence_error(front, sentence, NULL);
	sentence->coords_offset.w = TEXT_SIZE[id].x / 100.0;
	sentence->coords_offset.h = TEXT_SIZE[id].y / 100.0;
	sentence->coords_offset.x = TEXT_LOCATION[id].x / 100.0;
	sentence->coords_offset.y = TEXT_LOCATION[id].y / 100.0;
	sentence->coords.x = sentence->coords_offset.x * front->sdl.win_x;
	sentence->coords.w = sentence->coords_offset.w * front->sdl.win_x;
	sentence->coords.y = sentence->coords_offset.y * front->sdl.win_y;
	sentence->coords.h = sentence->coords_offset.h * front->sdl.win_y;
	_setText(front, sentence, NULL);
	_load_texture(front, sentence);
	sentence->node = lst_push(&front->sdl.sentence_lst, sentence);
	if (!sentence->node)
		_sentence_error(front, sentence, NULL);
	F_sentenceSetEvent(sentence);
}

void	F_sentenceUpdate(t_F *front, int id, const char *s)
{
	t_sentence	*curr;

	if (!front->sdl.sentence_lst)
		return (F_sentenceCreate(front, id));
	for (t_list *node = front->sdl.sentence_lst; node != NULL; node = node->next)
	{
		curr = node->content;
		if (!curr || curr->id != id)
			continue ;
		_setText(front, curr, s);
		_load_texture(front, curr);
		return ;
	}
	if (!front->sdl.sentence_lst)
		return (F_sentenceCreate(front, id));
}

void	F_sentenceResizeAll(t_F *front)
{
	t_sentence	*sentence;

	for (t_list *node = front->sdl.sentence_lst; node != NULL; node = node->next)
	{
		sentence = node->content;
		if (!sentence)
			continue ;
		sentence->coords.x = sentence->coords_offset.x * front->sdl.win_x;
		sentence->coords.w = sentence->coords_offset.w * front->sdl.win_x;
		sentence->coords.y = sentence->coords_offset.y * front->sdl.win_y;
		sentence->coords.h = sentence->coords_offset.h * front->sdl.win_y;
		_load_texture(front, sentence);
	}

}

void	F_sentenceDestroy(void *ptr)
{
	t_sentence	*sentence;

	if (!ptr)
		return ;
	sentence = ptr;
	str_delete(sentence->str);
	SDL_DestroyTexture(sentence->ptr);
	if (sentence->node)
		sentence->node->content = NULL;
	free(sentence);
}

//SECTION - utils

static void	_setText(t_F *front, t_sentence *sentence, const char *s)
{
	str_clear(sentence->str);
	if (TEXT_CONTENT[sentence->id] == NULL)
		_handle_content(front, sentence);
	else if (s != NULL)
		str_push(sentence->str, s);
	else
		str_printf(sentence->str, TEXT_CONTENT[sentence->id]);
}

static void	_load_texture(t_F *front, t_sentence *sentence)
{
	SDL_Surface	*surface;

	if (sentence->ptr)
		SDL_DestroyTexture(sentence->ptr);
	sentence->ptr = NULL;
	if (sentence->str->len == 0)
		return ;
	surface = TTF_RenderText_Shaded_Wrapped(front->sdl.text_font, sentence->str->buff, sentence->str->len, sentence->color, sentence->box_color, 0);
	if (!surface)
		_sentence_error(front, sentence, NULL);
	sentence->ptr = SDL_CreateTextureFromSurface(front->sdl.renderer, surface);
	SDL_DestroySurface(surface);
	if (!sentence->ptr)
		_sentence_error(front, sentence, NULL);
}

static void	_handle_content(t_F *front, t_sentence *sentence)
{
	int	n_player;

	(void)n_player;
	switch (sentence->id)
	{
		case (TEXT_TITLE_KART) : case (TEXT_GAME_KART) :
			str_printf(sentence->str, "todo:\nteam counter");
			// for (int i = 0; i != INFO_TEAM_NUM; i++)
			// {
			// 	n_player = 0;//TODO - msg event
			// 	// str_printf(sentence->str, "%s x %d\n", TEAMS_STR_RENDER[i], n_player);
			// }
			break ;
		case (TEXT_SETT_LIST) :
			str_printf(sentence->str, "AI player: %s\n", front->proc->info.is_ai ? "TRUE" : "FALSE");
			str_printf(sentence->str, "choosen team: %s\n", front->proc->info.is_team_lock ? "DEFAULT" : TEAMS_STR[front->proc->info.team]);
			str_printf(sentence->str, "team num: %d\n", front->proc->info.num_team); 
			break ;
		case (TEXT_GLOBAL_FPS) :
			str_printf(sentence->str, "Fps: %d", front->fps);
			break ;
		default :
			debug_log_int(front->proc, "handle_location: invalid id %d", sentence->id);
			_sentence_error(front, sentence, "Invalid special flag");
			break ;
	}
}

static void	_sentence_error(t_F *front, t_sentence *sentence, const char *err)
{
	F_sentenceDestroy(sentence);
	if (err == NULL)
		F_error(front, "Sentence creation fatal error");
	else
		F_error(front, err);
}
