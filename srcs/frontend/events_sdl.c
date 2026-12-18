/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_sdl.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 20:34:57 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/18 20:14:30 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_keypressed(t_F *front, uint8_t dir);
static void	_mousepressed(t_F *front);

/**
 * @brief Loops through SDL_PollEvent, the SDL utilities to intercept external
 * events (user input, window resize, new device, quit...)
 * 
 * @param front 
 */
void	F_events_sdl(t_F *front)
{
	SDL_Event	*event;
	SDL_Keycode	key;

	event = &front->sdl.event;
	while (SDL_PollEvent(event))
	{
		if (event->type == SDL_EVENT_KEY_DOWN)
		{
			key = event->key.key;
			debug_log_int(front->proc, "Pressed: %d", key);
			F_sentenceUpdate(front, TEXT_TITLE_MSG, "Input!");
			if (key == SDLK_ESCAPE)
			{
				msg_sendAll(front->proc, MSGE_QUIT, NULL);
				front->power_on = false;
			}
			else if (key == 13)//enter
			{
				msg_sendId(front->proc, MSGID_MASTER, MSGE_START, NULL);
				debug_log(front->proc, "request matchmaking done.");
			}
			else if (key == SDLK_UP || key == SDLK_W)
				_keypressed(front, MOVE_NORTH);
			else if (key == SDLK_DOWN || key == SDLK_S)
				_keypressed(front, MOVE_SOUTH);
			else if (key == SDLK_LEFT || key == SDLK_A)
				_keypressed(front, MOVE_WEST);
			else if (key == SDLK_RIGHT || key == SDLK_D)
				_keypressed(front, MOVE_EAST);
			else if (key == SDLK_0)
			{
				msg_sendId(front->proc, MSGID_MASTER, MSGE_DEBUG, NULL);
				debug_log(front->proc, "Debug request sent.");
			}
		}
		else if (event->type == SDL_EVENT_QUIT)
		{
			msg_sendAll(front->proc, MSGE_QUIT, NULL);
			front->power_on = false;
		}
		else if (event->type == SDL_EVENT_WINDOW_RESIZED)
		{
			F_screen_resizer(front);
		}
		else if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
		{
			_mousepressed(front);
		}
	}
}

/**
 * @brief recalcutes variables connected to screen/map size, then reload
 * 		the screen.
 * 
 * FORMULA: scaler_x = (pixels_screen(x) / map_size(x)) / SPRITE_SIZE
 * same for scaler_y
 * 
 * /SPRITE_SIZE is derived from =>	
 * 1 : SPRITE_SIZE = scaler : pixel_per_block
 * 
 * pixel_per_block = pixels_screen(x) / map_size(x)
 * 
 * @param front 
 * @param render {boolean} true if a screen reload is required
 */
void	F_screen_resizer(t_F *front)
{
	debug_log(front->proc, "Resizing screen...");
	SDL_GetWindowSize(front->sdl.window, &front->sdl.win_x, &front->sdl.win_y);
	front->scaler_screen.x = (float)front->sdl.win_x / 100.0;
	front->scaler_screen.y = (float)front->sdl.win_y / 100.0;
	if (front->info.is_playing && front->match)
	{
		front->scaler_grid.x = (float)front->sdl.win_x / (float)front->match->map_x;
		front->scaler_grid.x *= 0.9;
		front->scaler_grid.y = (float)front->sdl.win_y / (float)front->match->map_y;
	}
	F_sentenceResizeAll(front);
	SDL_RenderClear(front->sdl.renderer);
}

static void	_keypressed(t_F *front, uint8_t dir)
{
	if (front->info.is_playing == false)
		return ;
	msg_sendId(front->proc, MSGID_MASTER, MSGE_KART_DIR, &dir);
}

static void	_mousepressed(t_F *front)
{
	SDL_FRect	mouse;
	t_sentence	*sentence;

	SDL_GetMouseState(&mouse.x, &mouse.y);
	for (t_list *node = front->sdl.sentence_lst; node != NULL; node = node->next)
	{
		sentence = node->content;
		if (!sentence || !sentence->event)
			continue ;
		if (mouse.x < sentence->coords.x)
			continue ;
		if (mouse.x > sentence->coords.x + sentence->coords.w)
			continue ;
		if (mouse.y < sentence->coords.y)
			continue ;
		if (mouse.y > sentence->coords.y + sentence->coords.h)
			continue ;
		sentence->event(front, sentence);
	}
}
