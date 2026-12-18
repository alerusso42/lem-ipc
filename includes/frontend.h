/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frontend.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 12:16:42 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/18 20:41:25 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
//SECTION - includes
#include "lem-ipc.h"
#include "media.h"
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
# include <sys/msg.h>

//SECTION - defines
#define WINDOW_WIDTH	1920
#define WINDOW_HEIGTH	1080
#define FPS				(double)180
#define FRAME_TIME		(int)((1000000.0 / FPS) + 0.5)
//16 - 9 = 7(delay)
//SECTION - data structures

/**
 * @brief frontend main structure.
 * @param {t_sdl}		sdl data
 * @param {t_msg}		message queue buffer
 * @param {t_shared *}	shared memory ptr
 * @param {int}			message queue fd
 * 
 */
typedef struct s_frontend	t_F;

typedef struct s_sdl		t_sdl;
typedef struct s_textures	t_textures;
typedef struct s_sounds		t_sounds;
typedef struct s_fonts		t_fonts;
typedef struct s_sentence	t_sentence;

struct s_textures
{
	SDL_Texture	*ptr;
};

struct s_sounds
{
	MIX_Audio	*ptr;
};

struct s_fonts
{
	TTF_Font	*ptr;	
};

struct s_sentence
{
	SDL_FRect	coords;
	SDL_FRect	coords_offset;
	SDL_Texture	*ptr;
	t_list		*node;
	t_str		*str;
	void		(*event)(t_F*, t_sentence *);
	int			id;
	SDL_Color	color;
	SDL_Color	box_color;
	bool		box_enable;
};

typedef struct s_info_F
{
	uint8_t	is_paused:1;//true if the pause is on
	uint8_t	is_playing:1;//1=game mode; 0=title mode
}		t_info_F;

enum e_timer
{
	TIM_FPS,//used to delay frames
	TIM_SECOND,//used to handle 1 second events
	TIM_END,//test if no other clients are connected
	TIM_RENDER,//delay the render
	TIM_ANIMATION,//time of animation update
	TIM_TEST,//use to test stuff
	TIM_NUM
};

struct s_sdl
{
	t_textures		txt[TXT_NUM];
	t_sounds		sounds[SOUND_MUSIC_NUM];
	t_fonts			fonts[FONTS_NUM];
	t_list			*sentence_lst;
	SDL_Event		event;
	SDL_Window		*window;
	SDL_Renderer	*renderer;
	MIX_Mixer		*mixer;
	MIX_Track		*track;
	TTF_TextEngine	*text_engine;
	TTF_Font		*text_font;
	int				win_x;
	int				win_y;
};

struct s_frontend
{
	t_sdl		sdl;
	t_timer		timers[TIM_NUM];//used to manage time events
	int			team_size[INFO_TEAM_NUM];
	t_grid		*map_copy;//frontend game map
	t_player	*players_copy;//frontend game map
	t_match		*match;//ptr to shared memory
	t_grid		*map;//⚠️NEEDS s_map sem. ptr to shared memory
	t_player	*players;//⚠️NEEDS s_player sem. ptr to shared memory
	t_proc		*proc;//process data
	int			fps;
	int			fps_count;//counter used to count frames; reset by TIM_SECOND
	int			anim;//counter used to update animations
	t_fcoord	scaler_screen;//used to resize sprites to screen size
	t_fcoord	scaler_grid;//used to resize sprites to grid size
	t_info_F	info;
	bool		power_on;
};

#define TEAMS_STR_RENDER \
(const char *[])\
{\
	[INFO_TEAM_RED] 	= "Red   ",\
	[INFO_TEAM_YELLOW]	= "Yellow",\
	[INFO_TEAM_GREEN]	= "Green ",\
	[INFO_TEAM_BLUE]	= "Blue  ",\
}

//SECTION - functions

void	F_create(t_proc *data);
void	F_start(t_F *front, t_proc *data);
void	F_error(t_F *front, const char *err);
void	F_stop(t_F *front);
void	F_timeStart(t_F *front);
void	F_modeGame(t_F *front);
void	F_load_media(t_F *front, int type, int size);
void	F_loop(t_F *front);
void	F_events_queue(t_F *front);
void	F_events_sdl(t_F *front);
void	F_screen_resizer(t_F *front);
void	F_render_all(t_F *front);
void	F_render_sentences(t_F *front);
void	F_render_grid(t_F *front);
void	F_sentenceCreate(t_F *front, int id);
void	F_sentenceSetEvent(t_sentence *sentence);
void	F_sentenceUpdate(t_F *front, int id, const char *s);
void	F_sentenceResizeAll(t_F *front);
void	F_sentenceDestroy(void *ptr);