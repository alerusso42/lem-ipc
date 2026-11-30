/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_sdl.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 20:34:57 by alerusso42        #+#    #+#             */
/*   Updated: 2026/11/30 20:32:44 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_keypressed(t_F *front, uint8_t dir);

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
			F_txt_create(front, 3, "      input!     ");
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
		}
		else if (event->type == SDL_EVENT_QUIT)
		{
			msg_sendAll(front->proc, MSGE_QUIT, NULL);
			front->power_on = false;
		}
		else if (event->type == SDL_EVENT_WINDOW_RESIZED)
		{
			debug_log(front->proc, "Resizing screen...");
			SDL_GetWindowSize(front->sdl.window, &front->sdl.win_x, &front->sdl.win_y);
			F_render_reset(front);
		}
	}
}

static void	_keypressed(t_F *front, uint8_t dir)
{
	if (front->info.is_playing == false)
		return ;
	msg_sendId(front->proc, MSGID_MASTER, MSGE_KART_DIR, &dir);
}
