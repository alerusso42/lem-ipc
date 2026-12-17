/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 19:54:05 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/17 17:17:26 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_handle_location(t_F *front, t_sentence *sentence, void *data);
static void	_handle_size(t_F *front, t_sentence *sentence, void *data);
static void	_handle_content(t_F *front, t_sentence *sentence, void *data);
static void	_sentence_error(t_F *front, t_sentence *sentence, const char *err);

/**
 * @brief display a text (to implement better)
 * 
 * @param front 
 * @param id {e_text} the id from e_text enum
 * @param data {void*} ptr for data used by special texts id
 */
void	F_sentenceCreate(t_F *front, int id, void *data)
{
	SDL_Color	color;
	SDL_Color	color2;
	SDL_Surface	*surface;
	t_sentence	*sentence;

	if (id < 0 || id >= TEXT_END)
		F_error(front, "Bug: Received a sentence with wrong id");
	sentence = ft_calloc(1, sizeof(t_sentence));
	if (!sentence)
		return (F_error(front, "Fatal: sentence allocation error"));
	sentence->id = id;
	sentence->color.a = 255;
	sentence->color.r = (TEXT_FLAG[id] & TEXT_FLAG_RED) ? 255 : 0;
	sentence->color.g = (TEXT_FLAG[id] & TEXT_FLAG_GREEN) ? 255 : 0;
	sentence->color.b = (TEXT_FLAG[id] & TEXT_FLAG_BLUE) ? 255 : 0;
	sentence->box_color.a = (TEXT_FLAG[id] & TEXT_FLAG_BOX) ? 255 : 0;
	sentence->box_color.r = (TEXT_FLAG[id] & TEXT_FLAG_RED) ? 0 : 255;
	sentence->box_color.g = (TEXT_FLAG[id] & TEXT_FLAG_GREEN) ? 0 : 255;
	sentence->box_color.b = (TEXT_FLAG[id] & TEXT_FLAG_BLUE) ? 0 : 255;
	sentence->box_enable = (TEXT_FLAG[id] & TEXT_FLAG_BOX) ? true : false;
	if (str_new(&sentence->str, "") == 1)
		_sentence_error(front, sentence, NULL);
	if (TEXT_SIZE[id] == TEXT_SPECIAL_CASE)
		_handle_size(front, sentence, data);
	else
	{
		sentence->coords.w = TEXT_SIZE[id];
		sentence->coords.h = (float)TEXT_SIZE[id] / 4.0;
	}
	if (TEXT_LOCATION[id] == TEXT_SPECIAL_CASE)
		_handle_location(front, sentence, data);
	else
	{
		sentence->coords.x = TEXT_LOCATION[id] % MEDIA_GRID_SIZE;
		sentence->coords.y = TEXT_LOCATION[id] / MEDIA_GRID_SIZE;
	}
	if (TEXT_CONTENT[id] == TEXT_SPECIAL_CASE)
		_handle_content(front, sentence, data);
	else
	{
		str_printf(sentence->str, TEXT_CONTENT[id]);
	}
	sentence->coords.x = (sentence->coords.x / 100.0) * front->scaler_screen.x;
	sentence->coords.y = (sentence->coords.y / 100.0) * front->scaler_screen.y;
	sentence->coords.w = (sentence->coords.w / 100.0) * front->scaler_screen.x;
	sentence->coords.h = (sentence->coords.h / 100.0) * front->scaler_screen.y;
	surface = TTF_RenderText_LCD(front->sdl.text_font, sentence->str->buff, sentence->str->len, color, color2);
	if (!surface)
		_sentence_error(front, sentence, NULL);
	sentence->ptr = SDL_CreateTextureFromSurface(front->sdl.renderer, surface);
	SDL_DestroySurface(surface);
	if (!sentence->ptr)
		_sentence_error(front, sentence, NULL);
	if (lst_push(&front->sdl.sentence_lst, sentence) == NULL)
		_sentence_error(front, sentence, NULL);
	// SDL_RenderTexture(front->sdl.renderer, sentence->ptr, NULL, &sentence->coords);
}

void	F_sentenceDestroy(void *ptr)
{
	t_sentence	*sentence;

	if (!ptr)
		return ;
	sentence = ptr;
	free(sentence->timer);
	str_delete(sentence->str);
	SDL_DestroyTexture(sentence->ptr);
	*sentence = (t_sentence){0};
}

//SECTION - utils

static void	_handle_content(t_F *front, t_sentence *sentence, void *data)
{
	t_list2	*pair;//sett_idx|sett_num

	switch (sentence->id)
	{
		case (TEXT_TITLE_KART) : case (TEXT_GAME_KART) :
			if (!data)
				_sentence_error(front, sentence, "handle_content: NULL data");
			sentence->data.team = *(int *)data;
			str_printf(sentence->str, "%s X %d", EMOJI_MAP[sentence->data.team], 0);
			break ;
		case (TEXT_SETT_LIST) :
			if (!data)
				_sentence_error(front, sentence, "handle_content: NULL data");
			sentence->data.sett_size = *(int *)data;
			pair = data;
			str_printf(sentence->str, "%s: %s", (char *)pair->content1, (char *)pair->content2);
			break ;
		default :
			debug_log_int(front->proc, "handle_location: invalid id %d", sentence->id);
			_sentence_error(front, sentence, "Invalid special flag");
			break ;
	}
}

static void	_handle_location(t_F *front, t_sentence *sentence, void *data)
{
	t_list2	*pair;//sett_idx|sett_num
	int		quarter;

	switch (sentence->id)
	{
		case (TEXT_TITLE_KART) : case (TEXT_GAME_KART) :
			if (!data)
				_sentence_error(front, sentence, "handle_content: NULL data");
			sentence->data.team = *(int *)data;
			sentence->coords.x = 90.0;
			sentence->coords.y = 10 + (20.0 * *(int *)data);
			break ;
		case (TEXT_SETT_LIST) :
			pair = data;
			if (!pair || !pair->content1)
				_sentence_error(front, sentence, "handle_content: NULL data");
			quarter = *((int *)(pair->content1)) % 4;
			sentence->coords.x = 20.0 * quarter;
			sentence->coords.y = sentence->coords.h * *(int *)(pair->content1);
			break ;
		default :
			debug_log_int(front->proc, "handle_content: invalid id %d", sentence->id);
			_sentence_error(front, sentence, "Invalid special flag");
			break ;
	}
}

static void	_handle_size(t_F *front, t_sentence *sentence, void *data)
{
	t_list2	*pair;

	switch (sentence->id)
	{
		case (TEXT_SETT_LIST) :
			pair = data;
			if (!pair || !pair->content1 || !pair->content2)
				_sentence_error(front, sentence, "handle_content: NULL data");
			sentence->data.sett_size = *(int *)(pair->content2);
			if (sentence->data.sett_size < 0)
				sentence->data.sett_size = 1;
			sentence->coords.w = 19.0;
			sentence->coords.h = 50.0 / sentence->data.sett_size;
			break ;
		default :
			debug_log_int(front->proc, "handle_size: invalid id %d", sentence->id);
			_sentence_error(front, sentence, "Invalid special flag");
			break ;
	}
}

static void	_sentence_error(t_F *front, t_sentence *sentence, const char *err)
{
	F_sentenceDestroy(sentence);
	free(sentence);
	if (err == NULL)
		F_error(front, "Sentence creation fatal error");
	else
		F_error(front, err);
}
