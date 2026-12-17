/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   media.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso <alerusso@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 10:15:46 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/17 13:20:53 by alerusso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

//SECTION - defines
#define DIR_MEDIA 		"media/"
#define DIR_SOUNDS		DIR_MEDIA "sounds/"
#define DIR_TEXTURES	DIR_MEDIA "textures/"
#define DIR_FONTS		DIR_MEDIA "fonts/"

//SECTION - general utilities

enum e_media
{
	MEDIA_EXT_BMP = 0,
	MEDIA_EXT_JPG = 1,
	MEDIA_EXT_PNG = 2,
	MEDIA_EXT_NUM,
	MEDIA_SOUND 	= 1 << 0,	
	MEDIA_TEXTURE 	= 1 << 1,	
	MEDIA_FONT	 	= 1 << 2,
	MEDIA_GRID_SIZE	= 10,//used to place static text in the screen
};

#define EXT_ALLOWED \
(const char *[]) \
{\
	[MEDIA_EXT_BMP] =	".bmp",	\
	[MEDIA_EXT_JPG] =	".jpg",	\
	[MEDIA_EXT_PNG] =	".png",	\
	[MEDIA_EXT_NUM] =	NULL	\
}

//SECTION - sounds and music

enum e_sounds
{
	S_START,	
	S_END,
	S_BUMP,
	S_WALL_CRASH,
	S_DEATH,
	S_ELIMINATION,
	S_NEW_PLAYER,
	S_DEL_PLAYER,
	M_LOBBY,
	M_GAME,
	M_END,
	SOUND_MUSIC_NUM	
};

#define PATH_SOUNDS \
(const char *[])\
{\
	[S_START] = 		DIR_SOUNDS	"test.mp3", \
	[S_END] = 			DIR_SOUNDS	"test.mp3", \
	[S_BUMP] = 			DIR_SOUNDS	"test.mp3", \
	[S_WALL_CRASH] = 	DIR_SOUNDS	"wall_crash.mp3", \
	[S_DEATH] = 		DIR_SOUNDS	"EXPLOSION.mp3", \
	[S_ELIMINATION] = 	DIR_SOUNDS	"test.mp3", \
	[S_NEW_PLAYER] = 	DIR_SOUNDS	"test.mp3", \
	[S_DEL_PLAYER] = 	DIR_SOUNDS	"test.mp3", \
	[M_LOBBY] = 		DIR_SOUNDS	"test.mp3", \
	[M_GAME] = 			DIR_SOUNDS	"test.mp3", \
	[M_END] = 			DIR_SOUNDS	"test.mp3", \
	[SOUND_MUSIC_NUM] = NULL \
}

//SECTION - textures

enum e_textures
{
	T_WELCOME,
	T_KART_RED,
	T_KART_YELLOW,
	T_KART_GREEN,
	T_KART_BLUE,
	T_WALL,
	T_FLOOR,
	T_BOOM,
	TXT_NUM	
};

#define PATH_TEXTURES \
(const char	*[])\
{\
	[T_WELCOME] = DIR_TEXTURES "test.jpg", \
	[T_KART_RED] = DIR_TEXTURES "kart-red.png", \
	[T_KART_YELLOW] = DIR_TEXTURES "kart-yellow.png", \
	[T_KART_GREEN] = DIR_TEXTURES "kart-green.png", \
	[T_KART_BLUE] = DIR_TEXTURES "kart-blue.png", \
	[T_WALL] = DIR_TEXTURES "wall.png", \
	[T_FLOOR] = DIR_TEXTURES "floor.png", \
	[T_BOOM] = DIR_TEXTURES "EXPLOSION.png", \
	[TXT_NUM] = NULL \
}

enum e_animations
{
	ANIM_KART = 4,
	ANIM_BOOM = 6,
};

//SECTION - fonts

enum e_fonts
{
	F_CITY_CONTRASTS,
	FONTS_NUM
};

#define PATH_FONTS \
(const char	*[FONTS_NUM + 1])\
{\
	[F_CITY_CONTRASTS] = DIR_FONTS "city_contrasts.ttf", \
	[FONTS_NUM] = NULL \
}

//SECTION - text
//TODO - management with json files

enum e_text
{
	//title
	TEXT_TITLE_NAME,
	TEXT_TITLE_START,
	TEXT_TITLE_SETTINGS,
	TEXT_TITLE_MSG,
	TEXT_TITLE_KART,
	TEXT_TITLE_END,
	//title settings
	TEXT_SETT_LIST,
	TEXT_SETT_SAVE,
	TEXT_SETT_RESUME,
	TEXT_SETT_END,
	//game
	TEXT_GAME_SETTINGS,
	TEXT_GAME_MSG,
	TEXT_GAME_KART,
	TEXT_GAME_END,
	//game pause
	TEXT_PAUSE_EXIT,
	TEXT_PAUSE_RESUME,
	TEXT_PAUSE_END,
	//global
	TEXT_GLOBAL_FPS,
	TEXT_END,
	//special flags
	TEXT_SPECIAL_KART_COL = 0,
	TEXT_SPECIAL_KART_NUM,
	TEXT_SPECIAL_INFO_LIST,
	TEXT_SPECIAL_NUM,
	TEXT_SPECIAL_MARK = -1,
	//general flags
	TEXT_FLAG_NONE =	0,
	TEXT_FLAG_BOX =		1 << 0,
	TEXT_FLAG_RED =		1 << 1,
	TEXT_FLAG_GREEN =	1 << 2,
	TEXT_FLAG_BLUE =	1 << 3,
};

#define TEXT_SPECIAL \
(char *[])\
{\
	[TEXT_SPECIAL_KART_COL]		= "KART_COL",\
	[TEXT_SPECIAL_KART_NUM]		= "KART_NUM",\
	[TEXT_SPECIAL_INFO_LIST]	= "INFO_LIST",\
}

#define TEXT_CONTENT \
(char *[])\
{\
	[TEXT_TITLE_NAME] = "lem-ipc",\
	[TEXT_TITLE_START] = "START GAME",\
	[TEXT_TITLE_SETTINGS] = "SETTINGS",\
	[TEXT_TITLE_MSG] = "",\
	[TEXT_TITLE_KART] = "{KART_COL} X {KART_NUM}",\
	[TEXT_SETT_LIST] = "{INFO_LIST}",\
	[TEXT_SETT_SAVE] = "SAVE",\
	[TEXT_SETT_RESUME] = "RESUME",\
	[TEXT_GAME_SETTINGS] = "⚙️",\
	[TEXT_GAME_MSG] = "",\
	[TEXT_GAME_KART] = "{KART_COL} X {KART_NUM}",\
	[TEXT_PAUSE_RESUME] = "RESUME",\
	[TEXT_PAUSE_EXIT] = "EXIT",\
	[TEXT_GLOBAL_FPS] = "FPS: ",\
	[TEXT_END] = NULL\
}

#define GRID_PERCENTAGE(p)	(int)(((100.0 / (p == 0 ? 1 : p)) * (float)MEDIA_GRID_SIZE) + 0.5)	

#define TEXT_GET_POS(px, py) \
GRID_PERCENTAGE(px) + (GRID_PERCENTAGE(py) * MEDIA_GRID_SIZE)

#define TEXT_LOCATION \
(int [])\
{\
	[TEXT_TITLE_NAME] = TEXT_GET_POS(50, 10),\
	[TEXT_TITLE_START] = TEXT_GET_POS(50, 30),\
	[TEXT_TITLE_SETTINGS] = TEXT_GET_POS(50, 50),\
	[TEXT_TITLE_MSG] = TEXT_GET_POS(50, 70),\
	[TEXT_TITLE_KART] = TEXT_SPECIAL_MARK,\
	[TEXT_SETT_LIST] = TEXT_SPECIAL_MARK,\
	[TEXT_SETT_SAVE] = TEXT_GET_POS(50, 50),\
	[TEXT_SETT_RESUME] = TEXT_GET_POS(50, 70),\
	[TEXT_GAME_SETTINGS] = TEXT_GET_POS(90, 5),\
	[TEXT_GAME_MSG] = TEXT_SPECIAL_MARK,\
	[TEXT_GAME_KART] = TEXT_SPECIAL_MARK,\
	[TEXT_PAUSE_RESUME] = TEXT_GET_POS(50, 50),\
	[TEXT_PAUSE_EXIT] = TEXT_GET_POS(50, 70),\
	[TEXT_GLOBAL_FPS] = TEXT_SPECIAL_MARK,\
	[TEXT_END] = -1\
}

#define TEXT_SIZE \
(int [])\
{\
	[TEXT_TITLE_NAME] = 20,\
	[TEXT_TITLE_START] = 20,\
	[TEXT_TITLE_SETTINGS] = 10,\
	[TEXT_TITLE_MSG] = 10,\
	[TEXT_TITLE_KART] = 10,\
	[TEXT_SETT_LIST] = TEXT_SPECIAL_MARK,\
	[TEXT_SETT_SAVE] = 20,\
	[TEXT_SETT_RESUME] = 20,\
	[TEXT_GAME_SETTINGS] = 5,\
	[TEXT_GAME_MSG] = 10,\
	[TEXT_GAME_KART] = 10,\
	[TEXT_PAUSE_RESUME] = 20,\
	[TEXT_PAUSE_EXIT] = 20,\
	[TEXT_GLOBAL_FPS] = 5,\
	[TEXT_END] = -1\
}

#define TEXT_FLAG \
(int [])\
{\
	[TEXT_TITLE_NAME] = TEXT_FLAG_BOX,\
	[TEXT_TITLE_START] = TEXT_FLAG_BOX,\
	[TEXT_TITLE_SETTINGS] = TEXT_FLAG_BOX,\
	[TEXT_TITLE_MSG] = TEXT_FLAG_BOX | TEXT_FLAG_GREEN | TEXT_FLAG_RED,\
	[TEXT_TITLE_KART] = 0,\
	[TEXT_SETT_LIST] = 0,\
	[TEXT_SETT_SAVE] = TEXT_FLAG_BOX,\
	[TEXT_SETT_RESUME] = TEXT_FLAG_BOX,\
	[TEXT_GAME_SETTINGS] = TEXT_FLAG_BOX,\
	[TEXT_GAME_MSG] = TEXT_FLAG_BOX | TEXT_FLAG_GREEN | TEXT_FLAG_RED,\
	[TEXT_GAME_KART] = 0,\
	[TEXT_PAUSE_RESUME] = TEXT_FLAG_BOX,\
	[TEXT_PAUSE_EXIT] = TEXT_FLAG_BOX,\
	[TEXT_GLOBAL_FPS] = TEXT_FLAG_BOX,\
	[TEXT_END] = -1\
}
