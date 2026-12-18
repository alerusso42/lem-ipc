/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 21:10:04 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/18 20:17:01 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/frontend.h"

static void	_choose_coords(t_F *front, SDL_FRect *rect, int coord);
static void	_choose_texture_map(t_F *front, int coord, SDL_FRect *sprite, SDL_Texture **texture);
static bool	_choose_texture_player(t_F *front, int id, SDL_FRect *sprite, SDL_Texture **texture);
static bool	_choose_texture_explosion(t_F *front, int id, SDL_FRect *sprite, SDL_Texture **texture);

void	F_render_all(t_F *front)
{
	if (front->info.is_playing == true)
		F_render_grid(front);
	F_render_sentences(front);
	SDL_RenderPresent(front->sdl.renderer);
}

void	F_render_sentences(t_F *front)
{
	t_sentence	*sentence;

	for (t_list *node = front->sdl.sentence_lst; node != NULL; node = node->next)
	{
		sentence = node->content;
		if (!sentence || !sentence->ptr)
			continue ;
		if (SDL_RenderTexture(front->sdl.renderer, sentence->ptr, NULL, &sentence->coords) == false)
			F_error(front, "render error");
	}
}

//render the game grid.
void	F_render_grid(t_F *front)
{
	SDL_FRect	rect;
	SDL_FRect	sprite;
	SDL_Texture	*texture;

	rect.w = front->scaler_grid.x;
	rect.h = front->scaler_grid.y;
	grid_get_data(front->proc, front->map_copy, front->players_copy);
	sprite.h = INFO_SPRITE_SIZE;
	sprite.w = INFO_SPRITE_SIZE;
	for (int i = 0; i != front->match->map_area; i++)
	{
		_choose_coords(front, &rect, i);
		_choose_texture_map(front, i, &sprite, &texture);
		SDL_RenderTexture(front->sdl.renderer, texture, &sprite, &rect);
	}
	for (int i = 0; i != front->match->player_start_num; i++)
	{
		if (_choose_texture_player(front, i, &sprite, &texture) == false)
			continue ;
		_choose_coords(front, &rect, front->players_copy[i].coord);
		SDL_RenderTexture(front->sdl.renderer, texture, &sprite, &rect);
	}
	for (int i = 0; i != front->match->player_start_num; i++)
	{
		if (_choose_texture_explosion(front, i, &sprite, &texture) == false)
			continue ;
		_choose_coords(front, &rect, front->players_copy[i].coord);
		SDL_RenderTexture(front->sdl.renderer, texture, &sprite, &rect);
	}
}

static void	_choose_coords(t_F *front, SDL_FRect *rect, int coord)
{
	float	x;
	float	y;

	x = coord % front->match->map_x;
	y = coord / front->match->map_x;
	rect->x = x * front->scaler_grid.x;
	rect->y = y * front->scaler_grid.y;
}

static void	_choose_texture_map(t_F *front, int coord, SDL_FRect *sprite, SDL_Texture **texture)
{
	int	coord_x;

	sprite->x = 0;
	sprite->y = 0;
	if (grid_issquare_wall(front->proc, coord) == true)
	{
		*texture = front->sdl.txt[T_WALL].ptr;
		sprite->x = INFO_SPRITE_SIZE * (front->map_copy[coord].val - SQ_WALL);//damage level
		coord_x = coord % front->match->map_x;
		if (coord <= front->match->map_topr)
			sprite->y = INFO_SPRITE_SIZE * INFO_TEAM_RED;//top side
		else if (coord_x == (front->match->map_x - 1))
			sprite->y = INFO_SPRITE_SIZE * INFO_TEAM_YELLOW;//right side
		else if (coord >= front->match->map_botl)
			sprite->y = INFO_SPRITE_SIZE * INFO_TEAM_GREEN;//bot side
		else if (coord_x == 0)
			sprite->y = INFO_SPRITE_SIZE * INFO_TEAM_BLUE;//left side
		else
			sprite->y = INFO_SPRITE_SIZE * (INFO_TEAM_BLUE + 1);//center
	}
	else
		*texture = front->sdl.txt[T_FLOOR].ptr;
}

static bool	_choose_texture_player(t_F *front, int id, SDL_FRect *sprite, SDL_Texture **texture)
{
	if (front->players_copy[id].is_dead == true)
		return (false);
	*texture = front->sdl.txt[T_KART_RED + front->players[id].team].ptr;
	if (front->players_copy[id].is_stop || front->players_copy[id].is_stun)
		sprite->x = 0;
	else
		sprite->x = INFO_SPRITE_SIZE * (front->anim % ANIM_KART);
	sprite->y = INFO_SPRITE_SIZE * shift_reverse(front->players_copy[id].move_dir);
	return (true);
}

static bool	_choose_texture_explosion(t_F *front, int id, SDL_FRect *sprite, SDL_Texture **texture)
{
	if (front->players_copy[id].is_dead == false)
		return (false);
	if (front->players[id].anim_boom == 0)
		return (false);
	if (front->players[id].anim_boom >= front->anim + ANIM_BOOM)
		front->players[id].anim_boom = 0;
	*texture = front->sdl.txt[T_BOOM].ptr;
	sprite->x = INFO_SPRITE_SIZE * (front->anim - front->players[id].anim_boom);
	sprite->y = 0;
	return (true);
}
