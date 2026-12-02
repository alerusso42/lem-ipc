/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 21:10:04 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/02 11:23:12 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

void	F_render_reset(t_F *front)
{
	char	*txt;

	SDL_RenderClear(front->sdl.renderer);
	if (front->info.is_playing == true)
		return (F_render_grid(front));
	for (int i = 0; i != MAX_SENTENCE; i++)
	{
		txt = front->sdl.sentence[i].text;
		if (!txt)
			txt = TEXTS_MATCHMAKING[i];
		F_txt_create(front, i, txt);
	}
}

void	F_render_grid(t_F *front)
{
	float		x;
	float		y;
	SDL_FRect	rect;
	SDL_FRect	sprite;

	rect.w = (float)front->sdl.win_x / front->match->map_x;
	rect.h = (float)front->sdl.win_y / front->match->map_y;
	grid_get_data(front->proc, front->map_copy, front->players_copy);
	for (int i = 0; i != front->match->map_area; i++)
	{
		x = i % front->match->map_x;
		y = i / front->match->map_x;
		// rect.x = (float)front->sdl.win_x * (x / (float)front->match->map_x);
		// rect.y = (float)front->sdl.win_y * (y / (float)front->match->map_y);
		rect.x = x * front->scaler_x;
		rect.y = y * front->scaler_y;
		if (grid_issquare_wall(front->proc, i) == true)
			SDL_RenderTexture(front->sdl.renderer, front->sdl.txt[T_WALL].ptr, NULL, &rect);
		else
			SDL_RenderTexture(front->sdl.renderer, front->sdl.txt[T_FLOOR].ptr, NULL, &rect);
	}
	sprite.h = INFO_SPRITE_SIZE;
	sprite.w = INFO_SPRITE_SIZE;
	sprite.x = 0;
	sprite.y = 0;
	for (int i = 0; i != front->match->player_num; i++)
	{
		x = front->players_copy[i].map_id[CORNER_SW] % front->match->map_x;
		y = front->players_copy[i].map_id[CORNER_SW] / front->match->map_x;
		rect.x = x * front->scaler_x;
		rect.y = y * front->scaler_y;
		// rect.x = (float)front->sdl.win_x * (x / (float)front->match->map_x);
		// rect.y = (float)front->sdl.win_y * (y / (float)front->match->map_y);
		// rect.x += front->players_copy[i].edge.x;
		// rect.y -= front->players_copy[i].edge.y;
		rect.x += -(front->scaler_x / 4);
		rect.x += front->scaler_x * (front->players_copy[i].edge.x / INFO_SPRITE_SIZE);
		rect.y += -(front->scaler_y / 4);
		rect.y += front->scaler_y * (front->players_copy[i].edge.y / INFO_SPRITE_SIZE);
		rect.y -= (front->scaler_y / 2);
		if (front->players_copy[i].client_id == MSGID_MASTER)
		{
			// debug_log_int_int(front->proc, "Master float edges: x[%d]y[%d]", (int)front->players_copy[i].edge.x, (int)front->players_copy[i].edge.y);
			// debug_log_int(front->proc, "Master coord: sw[%d]", front->players_copy[i].map_id[0]);
			// debug_log_int(front->proc, "Master coord: nw[%d]", front->players_copy[i].map_id[1]);
			// debug_log_int(front->proc, "Master coord: ne[%d]", front->players_copy[i].map_id[2]);
			// debug_log_int(front->proc, "Master coord: se[%d]", front->players_copy[i].map_id[3]);
		}
		SDL_RenderTexture(front->sdl.renderer, front->sdl.txt[T_KART_RED + front->players[i].team].ptr, &sprite, &rect);
	}
}
